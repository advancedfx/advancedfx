using System;
using System.Diagnostics;
using System.Drawing;
using System.Threading;
using System.Windows.Forms;

namespace AfxGui.Tools.Cs2DemoUpgrade
{
    internal partial class DownloadDialog : Form
    {
        private readonly Cs2DemoUpgradeMain m_Service;
        private CancellationTokenSource m_Cts;

        private DownloadDialog()
        {
            InitializeComponent();
        }

        internal DownloadDialog(Cs2DemoUpgradeMain service)
            : this()
        {
            m_Service = service;
            this.Icon = Program.Icon;
            this.labelPath.Text = service.InstallDir;

            string sourcePrefix = "Source: ";
            this.linkRepo.Text = sourcePrefix + Cs2DemoUpgradeMain.RepoUrl;
            this.linkRepo.LinkArea = new LinkArea(sourcePrefix.Length, Cs2DemoUpgradeMain.RepoUrl.Length);
        }

        private void LinkRepo_LinkClicked(object sender, LinkLabelLinkClickedEventArgs e)
        {
            try
            {
                Process.Start(Cs2DemoUpgradeMain.RepoUrl);
            }
            catch
            {
            }
        }

        private async void DownloadButton_Click(object sender, EventArgs e)
        {
            m_Cts = new CancellationTokenSource();
            buttonDownload.Enabled = false;
            labelStatus.ForeColor = SystemColors.ControlText;
            labelStatus.Text = "Downloading and installing cs2-demo-upgrade...";
            UseWaitCursor = true;

            try
            {
                DemoUpgradeReleaseInfo release = await m_Service.CheckLatestReleaseAsync(m_Cts.Token);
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
                    labelStatus.Text = "";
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
