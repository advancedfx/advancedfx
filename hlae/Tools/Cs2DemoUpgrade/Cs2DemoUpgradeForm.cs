using System;
using System.Collections.Generic;
using System.Diagnostics;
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
        private CancellationTokenSource m_RunCts;
        private Form m_CloseAfterRun;

        private Cs2DemoUpgradeForm()
        {
            InitializeComponent();
			this.Icon = Program.Icon;
        }

        internal Cs2DemoUpgradeForm(Cs2DemoUpgradeMain service) : this()
        {
            m_Service = service;
            var settings = GlobalConfig.Instance.Settings.Cs2DemoUpgrade;
            outputFolderText.Text = settings.OutputFolder;
            outputFolderBrowserDialog.SelectedPath = settings.OutputFolder;
            checkUseOutputFolder.Checked = settings.UseOutputFolder;
            Shown += Cs2DemoUpgradeForm_Shown;
            buttonUpdate.Click += ButtonUpdate_Click;
            openFileDialog1.FileName = "";
            demosListView.ShowItemToolTips = true;
            demosListView.DragEnter += DemosListView_DragEnter;
            demosListView.DragDrop += DemosListView_DragDrop;
            demosListView.SelectedIndexChanged += (sender, e) => UpdateQueueControls();
            demosListView.ItemActivate += ShowDetails;
			demosListView.ListViewItemSorter = Comparer<ListViewItem>.Create((a, b) =>
			{
				var left = (DemoUpgradeItem)a.Tag;
				var right = (DemoUpgradeItem)b.Tag;

				return right.FileSize.CompareTo(left.FileSize);
			});
            var details = contextMenuStrip1.Items.Add("Show details", null, ShowDetails);
            var explore = contextMenuStrip1.Items.Add("Show output in Explorer", null, ShowOutput);
            contextMenuStrip1.Opening += (sender, e) =>
            {
                var item = SelectedDemo;
                details.Available = !string.IsNullOrEmpty(item?.Message);
                explore.Available = item?.Status == DemoUpgradeStatus.Done || item?.Status == DemoUpgradeStatus.DoneWithWarnings;
                e.Cancel = !details.Available && !explore.Available;
            };
            removeButton.Click += RemoveButton_Click;
            runButton.Click += RunButton_Click;
            cancelButton.Click += (sender, e) => CancelRun();
            FormClosing += Cs2DemoUpgradeForm_FormClosing;
            removeAllButton.Click += (sender, e) =>
            {
                demosListView.Items.Clear();
                summaryLabel.Text = "Demos: 0";
                UpdateQueueControls();
            };
            summaryLabel.Text = "Demos: 0";
            UpdateQueueControls();
        }

        protected override void Dispose(bool disposing)
        {
            if (disposing && !IsDisposed)
            {
                m_RunCts?.Cancel();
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
                    UpdateQueueControls();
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

            m_AvailableUpdate = null;
            UpdateQueueControls();
            await RefreshVersionAndCheckUpdatesAsync(targetRelease);
        }

        private void linkGithub_LinkClicked(object sender, System.Windows.Forms.LinkLabelLinkClickedEventArgs e)
        {
            System.Diagnostics.Process.Start(Cs2DemoUpgradeMain.RepoUrl);
        }

        private void DemosListView_DragEnter(object sender, DragEventArgs e)
        {
            if (addFilesButton.Enabled && e.Data.GetDataPresent(DataFormats.FileDrop))
			{
				e.Effect = e.AllowedEffect & DragDropEffects.Copy;
			}
        }

        private async void DemosListView_DragDrop(object sender, DragEventArgs e)
        {
            if (addFilesButton.Enabled && e.Data.GetData(DataFormats.FileDrop) is string[] paths)
			{
				await AddDemosAsync(paths);
			}
        }

        private async Task AddDemosAsync(string[] paths)
        {
            var existing = demosListView.Items.Cast<ListViewItem>().Select(row => ((DemoUpgradeItem)row.Tag).InputPath).ToArray();
            m_AddingDemos = true;
            summaryLabel.Text = "Adding demos...";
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
                if (!IsDisposed)
                {
                    summaryLabel.Text = $"Demos: {demosListView.Items.Count}";
                    UpdateQueueControls();
                }
            }
        }

        private void RemoveButton_Click(object sender, EventArgs e)
        {
            foreach (var row in demosListView.SelectedItems.Cast<ListViewItem>().ToArray())
			{
				row.Remove();
			}

            summaryLabel.Text = $"Demos: {demosListView.Items.Count}";
            UpdateQueueControls();
        }

        private async void RunButton_Click(object sender, EventArgs e)
        {
            var rows = demosListView.Items.Cast<ListViewItem>().ToArray();
            var items = rows.Select(row => 
			{
				var item = (DemoUpgradeItem)row.Tag;
				return new DemoUpgradeItem(item.InputPath, item.FileSize);
			}).ToArray();

            string outputFolder = checkUseOutputFolder.Checked ? outputFolderText.Text : null;
            List<DemoUpgradeBatch> batches;
            try
            {
                batches = m_Service.PrepareBatches(items, outputFolder);
            }
            catch (Exception ex) when (ex is IOException || ex is InvalidDataException)
            {
                MessageBox.Show(this, ex.Message, "Cannot prepare conversion", MessageBoxButtons.OK, MessageBoxIcon.Error);
                return;
            }

            var byPath = new Dictionary<string, ListViewItem>(StringComparer.OrdinalIgnoreCase);
            for (int i = 0; i < items.Length; i++)
            {
                byPath.Add(items[i].InputPath, rows[i]);
                rows[i].Tag = items[i];
                rows[i].Text = "Queued";
                rows[i].SubItems[2].Text = Path.GetDirectoryName(items[i].InputPath);
            }

            m_RunCts = new CancellationTokenSource();
            UpdateQueueControls();
            summaryLabel.Text = $"Upgrading {items.Length} demos...";
            try
            {
                IProgress<DemoUpgradeEvent> progress = new Progress<DemoUpgradeEvent>(ev =>
                {
                    if (!IsDisposed) ApplyEvent(byPath[ev.Input], ev);
                });
                var result = await m_Service.RunAsync(batches, progress.Report, m_RunCts.Token);
                if (IsDisposed) return;

                foreach (var row in rows)
                {
                    var item = (DemoUpgradeItem)row.Tag;
                    if (item.Status != DemoUpgradeStatus.Queued && item.Status != DemoUpgradeStatus.Upgrading) continue;

                    item.Status = result.Cancelled ? DemoUpgradeStatus.Cancelled : DemoUpgradeStatus.Failed;
                    item.Message = result.Cancelled ? null : result.FatalError ?? "No result received.";
                    row.Text = item.Status.ToString();
                    row.SubItems[2].Text = item.Message ?? Path.GetDirectoryName(item.InputPath);
                }

                int failed = items.Count(item => item.Status == DemoUpgradeStatus.Failed);
                int cancelled = items.Count(item => item.Status == DemoUpgradeStatus.Cancelled);
                int done = items.Length - failed - cancelled;
                summaryLabel.Text = $"Upgraded: {done}   Failed: {failed}   Cancelled: {cancelled}";
                if (done > 0)
				{
					summaryLabel.Text += "\nSaved as *_upgraded.dem " + (outputFolder == null ? "next to the original demos." : $"in {outputFolder}");
				}

                if (result.FatalError != null)
				{
					MessageBox.Show(this, result.FatalError, "Demo upgrade failed", MessageBoxButtons.OK, MessageBoxIcon.Error);
				}
            }
            finally
            {
                m_RunCts.Dispose();
                m_RunCts = null;
                if (!IsDisposed)
                {
                    UpdateQueueControls();
                    m_CloseAfterRun?.Close();
                }
            }
        }

        private static void ApplyEvent(ListViewItem row, DemoUpgradeEvent ev)
        {
            var item = (DemoUpgradeItem)row.Tag;
            switch (ev)
            {
                case DemoUpgradeEventStart _:
                    item.Status = DemoUpgradeStatus.Upgrading;
                    row.Text = "Upgrading";
                    break;
                case DemoUpgradeEventProgress progress:
                    if (progress.Total > 0)
					{
						row.Text = $"Upgrading {100.0 * progress.Done / progress.Total:0}%";
					}
                    break;
                case DemoUpgradeEventDone done:
                    item.Message = string.Join(Environment.NewLine, done.Warnings ?? Array.Empty<string>());
                    bool warnings = item.Message.Length > 0;
                    item.Status = warnings ? DemoUpgradeStatus.DoneWithWarnings : DemoUpgradeStatus.Done;
                    row.Text = warnings ? "Done (warnings)" : "Done";
                    row.SubItems[2].Text = warnings ? "Double-click for warnings" : Path.GetFileName(item.OutputPath);
                    break;
                case DemoUpgradeEventError error:
                    item.Status = DemoUpgradeStatus.Failed;
                    item.Message = error.Message ?? "Demo upgrade failed.";
                    row.Text = "Failed";
                    row.SubItems[2].Text = item.Message;
                    break;
            }
        }

        private DemoUpgradeItem SelectedDemo => demosListView.SelectedItems.Count == 1 ? (DemoUpgradeItem)demosListView.SelectedItems[0].Tag : null;

        private void ShowDetails(object sender, EventArgs e)
        {
            var item = SelectedDemo;
            if (string.IsNullOrEmpty(item?.Message)) return;

            MessageBox.Show(this, item.Message, Path.GetFileName(item.InputPath), MessageBoxButtons.OK,
                item.Status == DemoUpgradeStatus.Failed ? MessageBoxIcon.Error : MessageBoxIcon.Warning);
        }

        private void ShowOutput(object sender, EventArgs e)
        {
            var item = SelectedDemo;
            if (item == null) return;
            try
            {
                if (!System.IO.File.Exists(item.OutputPath))
				{
					throw new FileNotFoundException("Output file not found: " + item.OutputPath);
				}
                Process.Start("explorer.exe", $"/select,\"{item.OutputPath}\"");
            }
            catch (Exception ex) when (ex is IOException || ex is System.ComponentModel.Win32Exception)
            {
                MessageBox.Show(this, ex.Message, "Cannot show output", MessageBoxButtons.OK, MessageBoxIcon.Error);
            }
        }

        private void CancelRun()
        {
            cancelButton.Enabled = false;
            summaryLabel.Text = "Cancelling...";
            m_RunCts.Cancel();
        }

        private void Cs2DemoUpgradeForm_FormClosing(object sender, FormClosingEventArgs e)
        {
            if (m_RunCts == null) return;
            e.Cancel = true;
            if (m_CloseAfterRun != null) return;

            if (!m_RunCts.IsCancellationRequested && MessageBox.Show(this,
                "Cancel the upgrade and close?", Text,
                MessageBoxButtons.YesNo, MessageBoxIcon.Question, MessageBoxDefaultButton.Button2) != DialogResult.Yes)
			{
				return;
			}

            if (m_RunCts == null)
            {
                e.Cancel = false;
                return;
            }

            m_CloseAfterRun = e.CloseReason == CloseReason.FormOwnerClosing ? Owner : this;
            CancelRun();
        }

        private void UpdateQueueControls()
        {
            int count = demosListView.Items.Count;
            bool idle = !m_AddingDemos && m_RunCts == null;
            addFilesButton.Enabled = addFolderButton.Enabled = idle;
            removeButton.Enabled = idle && demosListView.SelectedItems.Count > 0;
            removeAllButton.Enabled = idle && count > 0;
            checkUseOutputFolder.Enabled = idle;
            outputFolderText.Enabled = browseOutputButton.Enabled = idle && checkUseOutputFolder.Checked;
            runButton.Enabled = idle && count > 0 && (!checkUseOutputFolder.Checked || outputFolderText.TextLength > 0);
            cancelButton.Enabled = m_RunCts != null && !m_RunCts.IsCancellationRequested;
            buttonUpdate.Enabled = idle && m_AvailableUpdate != null;
        }

        private void checkUseOutputFolder_CheckedChanged(object sender, EventArgs e)
        {
            GlobalConfig.Instance.Settings.Cs2DemoUpgrade.UseOutputFolder = checkUseOutputFolder.Checked;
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
                GlobalConfig.Instance.Settings.Cs2DemoUpgrade.OutputFolder = outputFolderText.Text;
                UpdateQueueControls();
            }
        }
    }
}
