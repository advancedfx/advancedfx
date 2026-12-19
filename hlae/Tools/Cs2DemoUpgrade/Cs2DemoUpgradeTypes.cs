using System;
using System.Collections.Generic;
using System.IO;
using System.Runtime.Serialization;
using System.Runtime.Serialization.Json;
using System.Text;

namespace AfxGui.Tools.Cs2DemoUpgrade
{
    internal enum DemoUpgradeStatus
    {
        Queued,
        Upgrading,
        Done,
        DoneWithWarnings,
        Failed,
        Cancelled
    }

    internal sealed class DemoUpgradeItem
    {
        public DemoUpgradeItem(string inputPath, long fileSize)
        {
            InputPath = inputPath;
			FileSize = fileSize;
        }

        public string InputPath { get; }
        public string OutputPath { get; set; }
        public string Message { get; set; }
        public DemoUpgradeStatus Status { get; set; } = DemoUpgradeStatus.Queued;
		public long FileSize { get; }
    }

    internal sealed class DemoUpgradeBatch
    {
        public DemoUpgradeBatch(string arguments)
        {
            Arguments = arguments;
        }

        public string Arguments { get; }
        public Dictionary<string, string> Outputs { get; } = new Dictionary<string, string>(StringComparer.OrdinalIgnoreCase);
    }

    [DataContract]
    internal abstract class DemoUpgradeEvent
    {
        [DataMember(Name = "input")]
        public string Input { get; set; }

        [DataContract]
        private sealed class EventHeader
        {
            [DataMember(Name = "event", IsRequired = true)]
            public string Kind { get; set; }
        }

        public static DemoUpgradeEvent FromJson(string json)
        {
            using (var stream = new MemoryStream(Encoding.UTF8.GetBytes(json)))
            {
                var header = (EventHeader)new DataContractJsonSerializer(typeof(EventHeader)).ReadObject(stream);
                Type type;
                switch (header.Kind)
                {
                    case "start": type = typeof(DemoUpgradeEventStart); break;
                    case "progress": type = typeof(DemoUpgradeEventProgress); break;
                    case "done": type = typeof(DemoUpgradeEventDone); break;
                    case "error": type = typeof(DemoUpgradeEventError); break;
                    default: return null;
                }

                stream.Position = 0;
                return (DemoUpgradeEvent)new DataContractJsonSerializer(type).ReadObject(stream);
            }
        }
    }

    [DataContract]
    internal sealed class DemoUpgradeEventStart : DemoUpgradeEvent
    {
        [DataMember(Name = "output")]
        public string Output { get; set; }
    }

    [DataContract]
    internal sealed class DemoUpgradeEventProgress : DemoUpgradeEvent
    {
        [DataMember(Name = "stage")]
        public string Stage { get; set; }
        [DataMember(Name = "done")]
        public long Done { get; set; }
        [DataMember(Name = "total")]
        public long Total { get; set; }
    }

    [DataContract]
    internal sealed class DemoUpgradeEventDone : DemoUpgradeEvent
    {
        [DataMember(Name = "output")]
        public string Output { get; set; }
        [DataMember(Name = "patch_from")]
        public string PatchFrom { get; set; }
        [DataMember(Name = "patch_to")]
        public string PatchTo { get; set; }
        [DataMember(Name = "bytes_in")]
        public ulong BytesIn { get; set; }
        [DataMember(Name = "bytes_out")]
        public ulong BytesOut { get; set; }
        [DataMember(Name = "elapsed_ms")]
        public long ElapsedMs { get; set; }
        [DataMember(Name = "warnings")]
        public string[] Warnings { get; set; }
    }

    [DataContract]
    internal sealed class DemoUpgradeEventError : DemoUpgradeEvent
    {
        [DataMember(Name = "message")]
        public string Message { get; set; }
    }

    internal sealed class DemoUpgradeRunResult
    {
        public bool Cancelled { get; set; }
        public string FatalError { get; set; }
    }

    internal sealed class DemoUpgradeReleaseInfo
    {
        public DemoUpgradeReleaseInfo(string version, string tagName, string downloadUrl, string assetName, string releaseUrl)
        {
            Version = version;
            TagName = tagName;
            DownloadUrl = downloadUrl;
            AssetName = assetName;
            ReleaseUrl = releaseUrl;
        }

        public string Version { get; }
        public string TagName { get; }
        public string DownloadUrl { get; }
        public string AssetName { get; }
        public string ReleaseUrl { get; }

        public static DemoUpgradeReleaseInfo ParseGitHubReleaseJson(string json)
        {
            GitHubReleaseDto dto;
            var serializer = new DataContractJsonSerializer(typeof(GitHubReleaseDto));
            using (var ms = new MemoryStream(Encoding.UTF8.GetBytes(json)))
            {
                dto = serializer.ReadObject(ms) as GitHubReleaseDto;
            }

            if (dto == null || string.IsNullOrWhiteSpace(dto.TagName)) throw new InvalidDataException("Release metadata is missing tag_name.");

            string version = dto.TagName.Trim().TrimStart('v', 'V');

            GitHubAssetDto selectedAsset = null;
            if (dto.Assets != null)
            {
                foreach (var asset in dto.Assets)
                {
                    if (asset?.Name != null
                        && asset.Name.StartsWith("cs2-demo-upgrade-", StringComparison.OrdinalIgnoreCase)
                        && asset.Name.EndsWith(".zip", StringComparison.OrdinalIgnoreCase))
                    {
                        selectedAsset = asset;
                        break;
                    }
                }
            }

            if (selectedAsset == null || string.IsNullOrWhiteSpace(selectedAsset.BrowserDownloadUrl))
			{
				throw new InvalidDataException("No downloadable .zip release asset found.");
			}

            return new DemoUpgradeReleaseInfo(version, dto.TagName.Trim(), selectedAsset.BrowserDownloadUrl, selectedAsset.Name, dto.HtmlUrl);
        }
    }

    [DataContract]
    internal sealed class GitHubReleaseDto
    {
        [DataMember(Name = "tag_name")]
        public string TagName { get; set; }

        [DataMember(Name = "html_url")]
        public string HtmlUrl { get; set; }

        [DataMember(Name = "assets")]
        public GitHubAssetDto[] Assets { get; set; }
    }

    [DataContract]
    internal sealed class GitHubAssetDto
    {
        [DataMember(Name = "name")]
        public string Name { get; set; }

        [DataMember(Name = "browser_download_url")]
        public string BrowserDownloadUrl { get; set; }
    }
}
