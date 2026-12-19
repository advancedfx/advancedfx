using System;
using System.Diagnostics;
using System.Drawing;
using System.Threading;
using System.Windows.Forms;

namespace AfxGui.Tools.Cs2DemoUpgrade
{
    internal partial class DownloadDialog : Form
    {
        private const string TrustWarning = "By clicking Download, you confirm that you trust this source.";
        private readonly Cs2DemoUpgradeMain m_Service;
        private readonly DemoUpgradeReleaseInfo m_Update;
        private CancellationTokenSource m_Cts;

        private DownloadDialog()
        {
            InitializeComponent();
        }

        internal DownloadDialog(Cs2DemoUpgradeMain service, DemoUpgradeReleaseInfo update = null)
            : this()
        {
            m_Service = service;
            m_Update = update;
            Icon = Program.Icon;
            AutoSize = true;
            labelPath.Text = service.InstallDir;
            labelStatus.Text = TrustWarning;
            labelStatus.ForeColor = SystemColors.ControlText;

            if (update != null)
            {
                Text = "Update CS2 Demo Upgrade";
                labelMessage.Text = $"Update CS2 Demo Upgrade to version {update.Version}?\r\n\r\n" +
                    "This replaces all files in the following folder, including any you added.";
            }

            const string prefix = "Source: ";
            string source = update == null
                ? Cs2DemoUpgradeMain.RepoUrl + "/releases/latest"
                : Cs2DemoUpgradeMain.RepoUrl + "/releases/tag/" + Uri.EscapeDataString(update.TagName);
            linkRepo.UseMnemonic = false;
            linkRepo.Text = prefix + source;
            linkRepo.Links.Clear();
            linkRepo.Links.Add(prefix.Length, source.Length, source);
        }

        private void LinkRepo_LinkClicked(object sender, LinkLabelLinkClickedEventArgs e)
        {
            try
            {
                Process.Start((string)e.Link.LinkData);
            }
            catch
            {
            }
        }

        private async void DownloadButton_Click(object sender, EventArgs e)
        {
            m_Cts = new CancellationTokenSource();
            buttonDownload.Enabled = false;
            labelStatus.Text = "Downloading and installing cs2-demo-upgrade...";
            UseWaitCursor = true;

            try
            {
                DemoUpgradeReleaseInfo release = m_Update ?? await m_Service.CheckLatestReleaseAsync(m_Cts.Token);
                await m_Service.DownloadAndInstallAsync(release, m_Cts.Token);

                if (!IsDisposed)
                {
                    DialogResult = DialogResult.OK;
                    Close();
                }
            }
            catch (OperationCanceledException)
            {
                if (!IsDisposed)
                {
                    DialogResult = DialogResult.Cancel;
                    Close();
                }
            }
            catch (Exception ex)
            {
                if (!IsDisposed)
                {
                    UseWaitCursor = false;
                    buttonDownload.Enabled = true;
                    labelStatus.Text = TrustWarning;
                    MessageBox.Show(
                        this,
                        "Failed to download cs2-demo-upgrade:\n\n" + ex.Message,
                        "Download Failed",
                        MessageBoxButtons.OK,
                        MessageBoxIcon.Error);
                }
            }
            finally
            {
                m_Cts?.Dispose();
                m_Cts = null;
            }
        }

        private void CancelButton_Click(object sender, EventArgs e)
        {
            if (m_Cts != null)
            {
                buttonCancel.Enabled = false;
                labelStatus.Text = "Cancelling...";
                try { m_Cts.Cancel(); } catch { }
                return;
            }

            DialogResult = DialogResult.Cancel;
            Close();
        }

        private void DownloadDialog_FormClosing(object sender, FormClosingEventArgs e)
        {
            try { m_Cts?.Cancel(); } catch { }
        }
    }
}
