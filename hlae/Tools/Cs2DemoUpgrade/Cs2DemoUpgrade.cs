using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.IO.Compression;
using System.Net;
using System.Text;
using System.Threading;
using System.Threading.Tasks;

namespace AfxGui.Tools.Cs2DemoUpgrade
{
    internal sealed class Cs2DemoUpgradeMain
    {
        public const string RepoUrl = "https://github.com/ChetdeJong/cs2-demo-upgrade";
        public const string DefaultLatestReleaseApiUrl = "https://api.github.com/repos/ChetdeJong/cs2-demo-upgrade/releases/latest";
        public const string ExecutableName = "cs2-demo-upgrade.exe";

        private readonly string m_InstallDir;
        private readonly string m_LatestReleaseApiUrl;

        public Cs2DemoUpgradeMain() : this(Path.Combine(Program.AppDataDir, "cs2-demo-upgrade"), DefaultLatestReleaseApiUrl)
        {
        }

        public Cs2DemoUpgradeMain(string installDir, string latestReleaseApiUrl)
        {
            m_InstallDir = Path.GetFullPath(installDir);
            m_LatestReleaseApiUrl = latestReleaseApiUrl;
        }

        public string InstallDir
        {
            get { return m_InstallDir; }
        }

        public string ExecutablePath
        {
            get { return Path.Combine(m_InstallDir, ExecutableName); }
        }

        public static List<DemoUpgradeItem> CollectDemoFiles(IEnumerable<string> paths, IEnumerable<string> existingPaths)
        {
            var seen = new HashSet<string>(existingPaths, StringComparer.OrdinalIgnoreCase);
            var items = new List<DemoUpgradeItem>();
            foreach (string path in paths)
            {
                string[] files;
                if (Directory.Exists(path))
                {
                    files = Directory.GetFiles(path, "*.dem", SearchOption.TopDirectoryOnly);
                    Array.Sort(files, StringComparer.OrdinalIgnoreCase);
                }
                else if (File.Exists(path))
                {
                    files = new[] { path };
                }
                else continue;

                foreach (string file in files)
                {
                    if (!file.EndsWith(".dem", StringComparison.OrdinalIgnoreCase)
                        || file.EndsWith("_upgraded.dem", StringComparison.OrdinalIgnoreCase))
					{
						continue;
					}

                    string fullPath = Path.GetFullPath(file);
                    if (seen.Add(fullPath)) 
					{
						var fileInfo = new FileInfo(fullPath);
						items.Add(new DemoUpgradeItem(fullPath, fileInfo.Length));
					}
                }
            }
            return items;
        }

        public List<DemoUpgradeBatch> PrepareBatches(IList<DemoUpgradeItem> items, string outputFolder)
        {
            if (outputFolder != null && !Directory.Exists(outputFolder))
			{
				throw new DirectoryNotFoundException($"Output folder does not exist: {outputFolder}");
			}

            var outputs = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
            var collisions = new SortedSet<string>(StringComparer.OrdinalIgnoreCase);

            foreach (var item in items)
            {
                string folder = outputFolder ?? Path.GetDirectoryName(item.InputPath);
                string name = Path.GetFileNameWithoutExtension(item.InputPath) + "_upgraded" + Path.GetExtension(item.InputPath);
                item.OutputPath = Path.Combine(folder, name);
                if (!outputs.Add(item.OutputPath)) collisions.Add(name);
            }

            if (collisions.Count > 0)
			{
				throw new InvalidDataException("Multiple demos would write to the same output file:\n\n" +
					string.Join("\n", collisions) + "\n\nRemove duplicate names or disable output folder.");
			}

            // Windows limit.
            int maxArguments = 24 * 1024 - ExecutablePath.Length - 3;
            const string flags = "--json --force";
            string multiFilePrefix = flags;
            if (outputFolder != null)
            {
                int trailingBackslashes = outputFolder.Length - outputFolder.TrimEnd('\\').Length;
                string escapedFolder = outputFolder + new string('\\', trailingBackslashes);
                multiFilePrefix += $" -o \"{escapedFolder}\"";
            }

            var batches = new List<DemoUpgradeBatch>();
            int start = 0;
            while (start < items.Count)
            {
                var inputs = new StringBuilder();
                int end = start;
                while (end < items.Count)
                {
                    string path = items[end].InputPath;
                    if (multiFilePrefix.Length + inputs.Length + path.Length + 3 > maxArguments) break;

                    inputs.Append(" \"").Append(path).Append('"');
                    end++;
                }

                int inputCount = end - start;
                string prefix;
                if (inputCount == 1 && outputFolder != null)
                {
                    prefix = flags + $" -o \"{items[start].OutputPath}\"";
                }
                else
                {
                    prefix = multiFilePrefix;
                }

                if (inputCount == 0 || prefix.Length + inputs.Length > maxArguments)
				{
					throw new PathTooLongException($"Command line too long for {items[start].InputPath}");
				}

                var batch = new DemoUpgradeBatch(prefix + inputs);
                for (int i = start; i < end; i++)
                    batch.Outputs.Add(items[i].InputPath, items[i].OutputPath);
                batches.Add(batch);
                start = end;
            }

            return batches;
        }

        public Task<DemoUpgradeRunResult> RunAsync(IEnumerable<DemoUpgradeBatch> batches,
            Action<DemoUpgradeEvent> onEvent, CancellationToken cancellationToken)
        {
            return Task.Run(() =>
            {
                var result = new DemoUpgradeRunResult();
                try
                {
                    foreach (var batch in batches)
                    {
                        if (cancellationToken.IsCancellationRequested) break;
                        result.FatalError = RunBatch(batch, onEvent, cancellationToken);
                        if (result.FatalError != null) break;
                    }
                }
                catch (Exception ex)
                {
                    result.FatalError = ex.Message;
                }

                result.Cancelled = cancellationToken.IsCancellationRequested;
                return result;
            });
        }

        private string RunBatch(DemoUpgradeBatch batch, Action<DemoUpgradeEvent> onEvent, CancellationToken cancellationToken)
        {
            var startInfo = new ProcessStartInfo
            {
                FileName = ExecutablePath,
                Arguments = batch.Arguments,
                UseShellExecute = false,
                CreateNoWindow = true,
                RedirectStandardInput = true,
                RedirectStandardOutput = true,
                RedirectStandardError = true,
                StandardOutputEncoding = Encoding.UTF8,
                StandardErrorEncoding = Encoding.UTF8
            };

            var active = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
            var existingPartials = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
            foreach (var output in batch.Outputs.Values)
            {
                if (File.Exists(output + ".partial")) existingPartials.Add(output);
            }
            if (cancellationToken.IsCancellationRequested) return null;

            using (var process = Process.Start(startInfo))
            {
                if (process == null) return "Could not start " + ExecutableName;

                try
                {
                    using (cancellationToken.Register(() => StopProcess(process)))
                    {
                        return ReadBatchEvents(process, batch, active, onEvent, cancellationToken);
                    }
                }
                catch (System.Runtime.Serialization.SerializationException) when (cancellationToken.IsCancellationRequested)
                {
                    return null;
                }
                finally
                {
                    if (!process.HasExited)
                    {
                        StopProcess(process);
                        process.WaitForExit();
                    }

                    string cleanupError = null;
                    foreach (string input in active)
                    {
                        string output = batch.Outputs[input];
                        if (existingPartials.Contains(output)) continue;
                        try { File.Delete(output + ".partial"); }
                        catch (Exception ex) when (ex is IOException || ex is UnauthorizedAccessException)
                        {
                            cleanupError = ex.Message;
                        }
                    }
                    if (cleanupError != null) throw new IOException(cleanupError);
                }
            }
        }

        private static string ReadBatchEvents(Process process, DemoUpgradeBatch batch, HashSet<string> active,
            Action<DemoUpgradeEvent> onEvent, CancellationToken cancellationToken)
        {
            var finished = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
            bool failedInput = false;
            string fatalError = null;

            process.StandardInput.Close();
            var stderr = process.StandardError.ReadToEndAsync();
            string line;
            while ((line = process.StandardOutput.ReadLine()) != null)
            {
                var ev = DemoUpgradeEvent.FromJson(line);
                if (ev == null) continue;

                if (ev is DemoUpgradeEventError failure && string.IsNullOrEmpty(failure.Input))
                {
                    fatalError = failure.Message ?? "Demo upgrade failed.";
                    continue;
                }

                if (ev.Input == null || !batch.Outputs.ContainsKey(ev.Input))
				{
					throw new InvalidDataException("Unexpected demo path in CLI output.");
				}

                if (ev is DemoUpgradeEventStart)
                {
                    active.Add(ev.Input);
                }
                else if (ev is DemoUpgradeEventDone || ev is DemoUpgradeEventError)
                {
                    active.Remove(ev.Input);
                    finished.Add(ev.Input);
                    if (ev is DemoUpgradeEventError) failedInput = true;
                }

                onEvent(ev);
            }

            process.WaitForExit();
            string error = stderr.GetAwaiter().GetResult().Trim();
            if (cancellationToken.IsCancellationRequested) return null;
            if (fatalError != null) return fatalError;

            bool expectedExit = process.ExitCode == 0 || (process.ExitCode == 1 && failedInput);
            if (expectedExit && finished.Count == batch.Outputs.Count) return null;
            if (error.Length > 0) return error;
            return $"{ExecutableName} exited with code {process.ExitCode} after reporting {finished.Count} of {batch.Outputs.Count} results.";
        }

        private static void StopProcess(Process process)
        {
            try { process.Kill(); }
            catch (InvalidOperationException) { }
        }

        public bool IsInstalled()
        {
            return File.Exists(ExecutablePath);
        }

        public Task<Version> GetInstalledVersionAsync(CancellationToken cancellationToken)
        {
            return Task.Run(GetInstalledVersion, cancellationToken);
        }

        private Version GetInstalledVersion()
        {
            if (!IsInstalled()) return null;

            var startInfo = new ProcessStartInfo
            {
                FileName = ExecutablePath,
                Arguments = "--version",
                UseShellExecute = false,
                CreateNoWindow = true,
                RedirectStandardInput = true,
                RedirectStandardOutput = true,
                StandardOutputEncoding = Encoding.UTF8
            };

            using (var process = Process.Start(startInfo))
            {
                if (process == null) return null;

                process.StandardInput.Close();
                var stdout = process.StandardOutput.ReadToEndAsync();
                if (!process.WaitForExit(5000))
                {
                    try { process.Kill(); } catch { }
                    return null;
                }

                if (process.ExitCode != 0)
                    return null;

                return ParseVersionOutput(stdout.GetAwaiter().GetResult());
            }
        }

        public static Version ParseVersionOutput(string stdout)
        {
            const string prefix = "cs2-demo-upgrade ";
            using (var reader = new StringReader(stdout ?? string.Empty))
            {
                string line = reader.ReadLine();
                if (line == null || !line.StartsWith(prefix, StringComparison.Ordinal)) return null;

                if (!Version.TryParse(line.Substring(prefix.Length), out var version))
				{
					return null;
				}

                return version;
            }
        }

        public async Task<DemoUpgradeReleaseInfo> CheckLatestReleaseAsync(CancellationToken cancellationToken)
        {
            var request = CreateRequest(m_LatestReleaseApiUrl, "application/vnd.github+json");
            using (var timeoutCts = CancellationTokenSource.CreateLinkedTokenSource(cancellationToken))
            {
                timeoutCts.CancelAfter(TimeSpan.FromSeconds(30));
                using (timeoutCts.Token.Register(() => request.Abort()))
                using (var response = (HttpWebResponse)await request.GetResponseAsync().ConfigureAwait(false))
                using (var stream = response.GetResponseStream())
                using (var reader = new StreamReader(stream, Encoding.UTF8))
                {
                    string json = await reader.ReadToEndAsync().ConfigureAwait(false);
                    return DemoUpgradeReleaseInfo.ParseGitHubReleaseJson(json);
                }
            }
        }

        public async Task DownloadAndInstallAsync(DemoUpgradeReleaseInfo release, CancellationToken cancellationToken)
        {
            string parentDir = Path.GetDirectoryName(m_InstallDir);
            Directory.CreateDirectory(parentDir);

            string token = Guid.NewGuid().ToString("N");
            string tempZipPath = Path.Combine(Path.GetTempPath(), "hlae-cs2-demo-upgrade-" + token + ".zip");
            string stagingRoot = Path.Combine(parentDir, "cs2-demo-upgrade.staging-" + token);
            string backupDir = Path.Combine(parentDir, "cs2-demo-upgrade.backup-" + token);

            try
            {
                await DownloadFileAsync(release.DownloadUrl, tempZipPath, cancellationToken).ConfigureAwait(false);

                ExtractZipSafely(tempZipPath, stagingRoot);
                string resolvedStageDir = ResolveExtractedRoot(stagingRoot);
                cancellationToken.ThrowIfCancellationRequested();

                bool movedExistingToBackup = false;
                try
                {
                    if (Directory.Exists(m_InstallDir))
                    {
                        Directory.Move(m_InstallDir, backupDir);
                        movedExistingToBackup = true;
                    }

                    Directory.Move(resolvedStageDir, m_InstallDir);
                }
                catch
                {
                    if (movedExistingToBackup && !Directory.Exists(m_InstallDir) && Directory.Exists(backupDir))
                    {
                        try { Directory.Move(backupDir, m_InstallDir); } catch { }
                    }
                    throw;
                }

                TryDeleteDirectory(backupDir);
            }
            finally
            {
                try { File.Delete(tempZipPath); } catch { }
                TryDeleteDirectory(stagingRoot);
            }
        }

        public static void ExtractZipSafely(string zipPath, string destinationDir)
        {
            Directory.CreateDirectory(destinationDir);
            string fullDestRoot = Path.GetFullPath(destinationDir);
            if (!fullDestRoot.EndsWith(Path.DirectorySeparatorChar.ToString(), StringComparison.Ordinal)) fullDestRoot += Path.DirectorySeparatorChar;

            using (var archive = ZipFile.OpenRead(zipPath))
            {
                foreach (var entry in archive.Entries)
                {
                    string relativePath = entry.FullName.Replace('/', Path.DirectorySeparatorChar);
                    string targetPath = Path.GetFullPath(Path.Combine(fullDestRoot, relativePath));
                    if (!targetPath.StartsWith(fullDestRoot, StringComparison.OrdinalIgnoreCase))
					{
						throw new InvalidDataException("Archive contains an unsafe path: " + entry.FullName);
					}

                    if (entry.FullName.EndsWith("/", StringComparison.Ordinal) || entry.FullName.EndsWith("\\", StringComparison.Ordinal))
                    {
                        Directory.CreateDirectory(targetPath);
                        continue;
                    }

                    Directory.CreateDirectory(Path.GetDirectoryName(targetPath));
                    entry.ExtractToFile(targetPath, overwrite: true);
                }
            }
        }

        private static string ResolveExtractedRoot(string stagingRoot)
        {
            if (File.Exists(Path.Combine(stagingRoot, ExecutableName))) return stagingRoot;

            string[] subDirs = Directory.GetDirectories(stagingRoot);
            string[] rootFiles = Directory.GetFiles(stagingRoot);
            if (rootFiles.Length == 0 && subDirs.Length == 1 && File.Exists(Path.Combine(subDirs[0], ExecutableName)))
			{
				return subDirs[0];
			}

            throw new InvalidDataException("Downloaded archive does not contain " + ExecutableName + ".");
        }

        private static async Task DownloadFileAsync(string url, string destinationPath, CancellationToken cancellationToken)
        {
            var request = CreateRequest(url, "application/octet-stream");
            using (var timeoutCts = CancellationTokenSource.CreateLinkedTokenSource(cancellationToken))
            {
                timeoutCts.CancelAfter(TimeSpan.FromMinutes(5));
                using (timeoutCts.Token.Register(() => request.Abort()))
                using (var response = (HttpWebResponse)await request.GetResponseAsync().ConfigureAwait(false))
                using (var responseStream = response.GetResponseStream())
                using (var fileStream = new FileStream(destinationPath, FileMode.Create, FileAccess.Write, FileShare.None, 81920, true))
                {
                    await responseStream.CopyToAsync(fileStream, 81920, timeoutCts.Token).ConfigureAwait(false);
                }
            }
        }

        private static HttpWebRequest CreateRequest(string url, string accept)
        {
            var request = (HttpWebRequest)WebRequest.Create(url);
            request.UserAgent = "HLAE";
            request.Accept = accept;
            request.ReadWriteTimeout = 60000;
            return request;
        }

        private static void TryDeleteDirectory(string path)
        {
            try
            {
                if (Directory.Exists(path)) Directory.Delete(path, true);
            }
            catch
            {
            }
        }
    }
}
