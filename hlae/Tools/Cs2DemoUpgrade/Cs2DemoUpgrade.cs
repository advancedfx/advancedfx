using System;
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

        public bool IsInstalled()
        {
            return File.Exists(ExecutablePath);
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
