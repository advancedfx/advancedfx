using System;
using System.IO;
using System.Linq;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace AfxGui.Tools.Cs2DemoUpgrade
{
    public partial class Cs2DemoUpgradeForm : System.Windows.Forms.Form
    {
        private readonly Cs2DemoUpgradeMain m_Service;
        private readonly CancellationTokenSource m_BackgroundCts = new CancellationTokenSource();
        private DemoUpgradeReleaseInfo m_AvailableUpdate;
        private bool m_AddingDemos;

        private Cs2DemoUpgradeForm()
        {
            InitializeComponent();
        }

        internal Cs2DemoUpgradeForm(Cs2DemoUpgradeMain service) : this()
        {
            m_Service = service;
            Shown += Cs2DemoUpgradeForm_Shown;
            buttonUpdate.Click += ButtonUpdate_Click;
            openFileDialog1.FileName = "";
            demosListView.ShowItemToolTips = true;
            demosListView.DragEnter += DemosListView_DragEnter;
            demosListView.DragDrop += DemosListView_DragDrop;
            demosListView.SelectedIndexChanged += (sender, e) => UpdateQueueControls();
            removeButton.Click += RemoveButton_Click;
            removeAllButton.Click += (sender, e) =>
            {
                demosListView.Items.Clear();
                UpdateQueueControls();
            };
            UpdateQueueControls();
        }

        protected override void Dispose(bool disposing)
        {
            if (disposing && !IsDisposed)
            {
                m_BackgroundCts.Cancel();
                m_BackgroundCts.Dispose();
                components?.Dispose();
            }
            base.Dispose(disposing);
        }

        private async void Cs2DemoUpgradeForm_Shown(object sender, EventArgs e)
        {
            await RefreshVersionAndCheckUpdatesAsync();
        }

        private async Task RefreshVersionAndCheckUpdatesAsync(DemoUpgradeReleaseInfo latest = null)
        {
            CancellationToken ct = m_BackgroundCts.Token;
            labelUpdateStatus.Text = "Checking for updates...";
            try
            {
                Version installed = await m_Service.GetInstalledVersionAsync(ct);
                if (ct.IsCancellationRequested) return;

				string installedVersion = installed?.ToString() ?? "unknown";
                labelVersion.Text = $"Version: {installedVersion}";

                if (installed == null)
                {
                    labelUpdateStatus.Text = "Could not read installed version";
                    return;
                }

                if (latest == null) latest = await m_Service.CheckLatestReleaseAsync(ct);
                if (ct.IsCancellationRequested) return;

                if (Version.Parse(latest.Version) > installed)
                {
                    m_AvailableUpdate = latest;
                    labelUpdateStatus.Text = $"New version available ({latest.Version})";
                    buttonUpdate.Enabled = true;
                }
                else
                {
                    labelUpdateStatus.Text = "Up to date";
                }
            }
            catch (Exception)
            {
                if (!ct.IsCancellationRequested) labelUpdateStatus.Text = "Update check failed";
            }
        }

        private async void ButtonUpdate_Click(object sender, EventArgs e)
        {
            var targetRelease = m_AvailableUpdate;
            using (var prompt = new DownloadDialog(m_Service, targetRelease))
            {
                if (prompt.ShowDialog(this) != DialogResult.OK) return;
            }

            buttonUpdate.Enabled = false;
            await RefreshVersionAndCheckUpdatesAsync(targetRelease);
        }

        private void linkGithub_LinkClicked(object sender, System.Windows.Forms.LinkLabelLinkClickedEventArgs e)
        {
            System.Diagnostics.Process.Start(Cs2DemoUpgradeMain.RepoUrl);
        }

        private void DemosListView_DragEnter(object sender, DragEventArgs e)
        {
            if (!m_AddingDemos && e.Data.GetDataPresent(DataFormats.FileDrop))
                e.Effect = e.AllowedEffect & DragDropEffects.Copy;
        }

        private async void DemosListView_DragDrop(object sender, DragEventArgs e)
        {
            if (!m_AddingDemos && e.Data.GetData(DataFormats.FileDrop) is string[] paths)
			{
				await AddDemosAsync(paths);
			}
        }

        private async Task AddDemosAsync(string[] paths)
        {
            var existing = demosListView.Items.Cast<ListViewItem>().Select(row => ((DemoUpgradeItem)row.Tag).InputPath).ToArray();
            m_AddingDemos = true;
            UpdateQueueControls();
            try
            {
                var items = await Task.Run(() => Cs2DemoUpgradeMain.CollectDemoFiles(paths, existing));
                if (IsDisposed) return;

                var rows = items.Select(item => new ListViewItem(new[]
                {
                    item.Status.ToString(),
                    Path.GetFileName(item.InputPath),
                    Path.GetDirectoryName(item.InputPath)
                })
                {
                    Tag = item,
                    ToolTipText = item.InputPath
                }).ToArray();

                demosListView.Items.AddRange(rows);
            }
            catch (Exception ex) when (ex is IOException || ex is UnauthorizedAccessException)
            {
                if (!IsDisposed)
				{
					MessageBox.Show(this, ex.Message, "Could not add demos", MessageBoxButtons.OK, MessageBoxIcon.Error);
				}
            }
            finally
            {
                m_AddingDemos = false;
                if (!IsDisposed) UpdateQueueControls();
            }
        }

        private void RemoveButton_Click(object sender, EventArgs e)
        {
            foreach (var row in demosListView.SelectedItems.Cast<ListViewItem>().ToArray())
			{
				row.Remove();
			}

            UpdateQueueControls();
        }

        private void UpdateQueueControls()
        {
            int count = demosListView.Items.Count;
            addFilesButton.Enabled = addFolderButton.Enabled = !m_AddingDemos;
            removeButton.Enabled = !m_AddingDemos && demosListView.SelectedItems.Count > 0;
            removeAllButton.Enabled = !m_AddingDemos && count > 0;
            runButton.Enabled = !m_AddingDemos && count > 0 && (!checkUseOutputFolder.Checked || outputFolderText.TextLength > 0);
            summaryLabel.Text = m_AddingDemos ? "Adding demos..." : $"Queued: {count}";
        }

        private void checkUseOutputFolder_CheckedChanged(object sender, EventArgs e)
        {
            outputFolderText.Enabled = checkUseOutputFolder.Checked;
            browseOutputButton.Enabled = checkUseOutputFolder.Checked;
            UpdateQueueControls();
        }

        private async void addFilesButton_Click(object sender, EventArgs e)
        {
            if (openFileDialog1.ShowDialog(this) == DialogResult.OK)
			{
				await AddDemosAsync(openFileDialog1.FileNames);
			}
        }

        private async void addFolderButton_Click(object sender, EventArgs e)
        {
            if (inputFolderBrowserDialog.ShowDialog(this) == DialogResult.OK)
			{
				await AddDemosAsync(new[] { inputFolderBrowserDialog.SelectedPath });
			}
        }

        private void browseOutputButton_Click(object sender, EventArgs e)
        {
            if (outputFolderBrowserDialog.ShowDialog(this) == DialogResult.OK)
            {
                outputFolderText.Text = outputFolderBrowserDialog.SelectedPath;
                UpdateQueueControls();
            }
        }
    }
}
