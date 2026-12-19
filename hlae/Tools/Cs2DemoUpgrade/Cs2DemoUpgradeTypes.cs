using System;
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
        public DemoUpgradeItem(string inputPath)
        {
            InputPath = inputPath;
        }

        public string InputPath { get; }
        public DemoUpgradeStatus Status { get; set; } = DemoUpgradeStatus.Queued;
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
