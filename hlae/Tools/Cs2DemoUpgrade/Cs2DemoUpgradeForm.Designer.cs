using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace AfxGui.Tools.Cs2DemoUpgrade
{
    partial class Cs2DemoUpgradeForm
    {
        private System.Windows.Forms.TableLayoutPanel rootPanel;

        private void InitializeComponent()
        {
            this.components = new System.ComponentModel.Container();
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(Cs2DemoUpgradeForm));
            this.rootPanel = new System.Windows.Forms.TableLayoutPanel();
            this.tableLayoutPanel1 = new System.Windows.Forms.TableLayoutPanel();
            this.linkGithub = new System.Windows.Forms.LinkLabel();
            this.topBarPanel = new System.Windows.Forms.FlowLayoutPanel();
            this.labelVersion = new System.Windows.Forms.Label();
            this.buttonUpdate = new System.Windows.Forms.Button();
            this.labelUpdateStatus = new System.Windows.Forms.Label();
            this.topControlsPanel = new System.Windows.Forms.FlowLayoutPanel();
            this.addFilesButton = new System.Windows.Forms.Button();
            this.addFolderButton = new System.Windows.Forms.Button();
            this.removeButton = new System.Windows.Forms.Button();
            this.removeAllButton = new System.Windows.Forms.Button();
            this.labelHint = new System.Windows.Forms.Label();
            this.bottomOptionsPanel = new System.Windows.Forms.TableLayoutPanel();
            this.checkUseOutputFolder = new System.Windows.Forms.CheckBox();
            this.outputFolderText = new System.Windows.Forms.TextBox();
            this.browseOutputButton = new System.Windows.Forms.Button();
            this.bottomControlsPanel = new System.Windows.Forms.FlowLayoutPanel();
            this.runButton = new System.Windows.Forms.Button();
            this.cancelButton = new System.Windows.Forms.Button();
            this.demosListView = new System.Windows.Forms.ListView();
            this.Status = ((System.Windows.Forms.ColumnHeader)(new System.Windows.Forms.ColumnHeader()));
            this.File = ((System.Windows.Forms.ColumnHeader)(new System.Windows.Forms.ColumnHeader()));
            this.Details = ((System.Windows.Forms.ColumnHeader)(new System.Windows.Forms.ColumnHeader()));
            this.contextMenuStrip1 = new System.Windows.Forms.ContextMenuStrip(this.components);
            this.summaryLabel = new System.Windows.Forms.Label();
            this.openFileDialog1 = new System.Windows.Forms.OpenFileDialog();
            this.inputFolderBrowserDialog = new System.Windows.Forms.FolderBrowserDialog();
            this.outputFolderBrowserDialog = new System.Windows.Forms.FolderBrowserDialog();
            this.rootPanel.SuspendLayout();
            this.tableLayoutPanel1.SuspendLayout();
            this.topBarPanel.SuspendLayout();
            this.topControlsPanel.SuspendLayout();
            this.bottomOptionsPanel.SuspendLayout();
            this.bottomControlsPanel.SuspendLayout();
            this.SuspendLayout();
            // 
            // rootPanel
            // 
            this.rootPanel.ColumnCount = 1;
            this.rootPanel.ColumnStyles.Add(new System.Windows.Forms.ColumnStyle(System.Windows.Forms.SizeType.Percent, 100F));
            this.rootPanel.Controls.Add(this.tableLayoutPanel1, 0, 0);
            this.rootPanel.Controls.Add(this.topControlsPanel, 0, 1);
            this.rootPanel.Controls.Add(this.bottomOptionsPanel, 0, 3);
            this.rootPanel.Controls.Add(this.bottomControlsPanel, 0, 5);
            this.rootPanel.Controls.Add(this.demosListView, 0, 2);
            this.rootPanel.Controls.Add(this.summaryLabel, 0, 4);
            this.rootPanel.Dock = System.Windows.Forms.DockStyle.Fill;
            this.rootPanel.Location = new System.Drawing.Point(0, 0);
            this.rootPanel.Name = "rootPanel";
            this.rootPanel.Padding = new System.Windows.Forms.Padding(10);
            this.rootPanel.RowCount = 6;
            this.rootPanel.RowStyles.Add(new System.Windows.Forms.RowStyle());
            this.rootPanel.RowStyles.Add(new System.Windows.Forms.RowStyle());
            this.rootPanel.RowStyles.Add(new System.Windows.Forms.RowStyle(System.Windows.Forms.SizeType.Percent, 100F));
            this.rootPanel.RowStyles.Add(new System.Windows.Forms.RowStyle());
            this.rootPanel.RowStyles.Add(new System.Windows.Forms.RowStyle());
            this.rootPanel.RowStyles.Add(new System.Windows.Forms.RowStyle());
            this.rootPanel.Size = new System.Drawing.Size(1020, 516);
            this.rootPanel.TabIndex = 0;
            // 
            // tableLayoutPanel1
            // 
            this.tableLayoutPanel1.AutoSize = true;
            this.tableLayoutPanel1.AutoSizeMode = System.Windows.Forms.AutoSizeMode.GrowAndShrink;
            this.tableLayoutPanel1.ColumnCount = 2;
            this.tableLayoutPanel1.ColumnStyles.Add(new System.Windows.Forms.ColumnStyle(System.Windows.Forms.SizeType.Percent, 100F));
            this.tableLayoutPanel1.ColumnStyles.Add(new System.Windows.Forms.ColumnStyle());
            this.tableLayoutPanel1.Controls.Add(this.linkGithub, 1, 0);
            this.tableLayoutPanel1.Controls.Add(this.topBarPanel, 0, 0);
            this.tableLayoutPanel1.Dock = System.Windows.Forms.DockStyle.Fill;
            this.tableLayoutPanel1.Location = new System.Drawing.Point(13, 13);
            this.tableLayoutPanel1.Name = "tableLayoutPanel1";
            this.tableLayoutPanel1.RowCount = 1;
            this.tableLayoutPanel1.RowStyles.Add(new System.Windows.Forms.RowStyle(System.Windows.Forms.SizeType.Percent, 100F));
            this.tableLayoutPanel1.Size = new System.Drawing.Size(994, 32);
            this.tableLayoutPanel1.TabIndex = 0;
            // 
            // linkGithub
            // 
            this.linkGithub.Anchor = System.Windows.Forms.AnchorStyles.Right;
            this.linkGithub.AutoSize = true;
            this.linkGithub.Location = new System.Drawing.Point(943, 8);
            this.linkGithub.Name = "linkGithub";
            this.linkGithub.Size = new System.Drawing.Size(48, 16);
            this.linkGithub.TabIndex = 3;
            this.linkGithub.TabStop = true;
            this.linkGithub.Text = "GitHub";
            this.linkGithub.LinkClicked += new System.Windows.Forms.LinkLabelLinkClickedEventHandler(this.linkGithub_LinkClicked);
            // 
            // topBarPanel
            // 
            this.topBarPanel.AutoSize = true;
            this.topBarPanel.AutoSizeMode = System.Windows.Forms.AutoSizeMode.GrowAndShrink;
            this.topBarPanel.Controls.Add(this.labelVersion);
            this.topBarPanel.Controls.Add(this.buttonUpdate);
            this.topBarPanel.Controls.Add(this.labelUpdateStatus);
            this.topBarPanel.Dock = System.Windows.Forms.DockStyle.Fill;
            this.topBarPanel.Location = new System.Drawing.Point(0, 0);
            this.topBarPanel.Margin = new System.Windows.Forms.Padding(0);
            this.topBarPanel.Name = "topBarPanel";
            this.topBarPanel.Size = new System.Drawing.Size(940, 32);
            this.topBarPanel.TabIndex = 1;
            this.topBarPanel.WrapContents = false;
            // 
            // labelVersion
            // 
            this.labelVersion.Anchor = System.Windows.Forms.AnchorStyles.Left;
            this.labelVersion.AutoSize = true;
            this.labelVersion.Location = new System.Drawing.Point(3, 8);
            this.labelVersion.Name = "labelVersion";
            this.labelVersion.Size = new System.Drawing.Size(68, 16);
            this.labelVersion.TabIndex = 0;
            this.labelVersion.Text = "Version: ...";
            // 
            // buttonUpdate
            // 
            this.buttonUpdate.AutoSize = true;
            this.buttonUpdate.AutoSizeMode = System.Windows.Forms.AutoSizeMode.GrowAndShrink;
            this.buttonUpdate.Enabled = false;
            this.buttonUpdate.Location = new System.Drawing.Point(77, 3);
            this.buttonUpdate.Name = "buttonUpdate";
            this.buttonUpdate.Padding = new System.Windows.Forms.Padding(8, 0, 8, 0);
            this.buttonUpdate.Size = new System.Drawing.Size(78, 26);
            this.buttonUpdate.TabIndex = 1;
            this.buttonUpdate.Text = "Update";
            this.buttonUpdate.UseVisualStyleBackColor = true;
            // 
            // labelUpdateStatus
            // 
            this.labelUpdateStatus.Anchor = System.Windows.Forms.AnchorStyles.Left;
            this.labelUpdateStatus.AutoSize = true;
            this.labelUpdateStatus.Location = new System.Drawing.Point(161, 8);
            this.labelUpdateStatus.Name = "labelUpdateStatus";
            this.labelUpdateStatus.Size = new System.Drawing.Size(0, 16);
            this.labelUpdateStatus.TabIndex = 2;
            // 
            // topControlsPanel
            // 
            this.topControlsPanel.AutoSize = true;
            this.topControlsPanel.Controls.Add(this.addFilesButton);
            this.topControlsPanel.Controls.Add(this.addFolderButton);
            this.topControlsPanel.Controls.Add(this.removeButton);
            this.topControlsPanel.Controls.Add(this.removeAllButton);
            this.topControlsPanel.Controls.Add(this.labelHint);
            this.topControlsPanel.Dock = System.Windows.Forms.DockStyle.Fill;
            this.topControlsPanel.Location = new System.Drawing.Point(13, 51);
            this.topControlsPanel.Name = "topControlsPanel";
            this.topControlsPanel.Size = new System.Drawing.Size(994, 32);
            this.topControlsPanel.TabIndex = 1;
            // 
            // addFilesButton
            // 
            this.addFilesButton.Anchor = System.Windows.Forms.AnchorStyles.Left;
            this.addFilesButton.AutoSize = true;
            this.addFilesButton.AutoSizeMode = System.Windows.Forms.AutoSizeMode.GrowAndShrink;
            this.addFilesButton.Location = new System.Drawing.Point(3, 3);
            this.addFilesButton.Name = "addFilesButton";
            this.addFilesButton.Padding = new System.Windows.Forms.Padding(8, 0, 8, 0);
            this.addFilesButton.Size = new System.Drawing.Size(90, 26);
            this.addFilesButton.TabIndex = 0;
            this.addFilesButton.Text = "Add Files";
            this.addFilesButton.UseVisualStyleBackColor = true;
            this.addFilesButton.Click += new System.EventHandler(this.addFilesButton_Click);
            // 
            // addFolderButton
            // 
            this.addFolderButton.Anchor = System.Windows.Forms.AnchorStyles.Left;
            this.addFolderButton.AutoSize = true;
            this.addFolderButton.AutoSizeMode = System.Windows.Forms.AutoSizeMode.GrowAndShrink;
            this.addFolderButton.Location = new System.Drawing.Point(99, 3);
            this.addFolderButton.Name = "addFolderButton";
            this.addFolderButton.Padding = new System.Windows.Forms.Padding(8, 0, 8, 0);
            this.addFolderButton.Size = new System.Drawing.Size(100, 26);
            this.addFolderButton.TabIndex = 1;
            this.addFolderButton.Text = "Add Folder";
            this.addFolderButton.UseVisualStyleBackColor = true;
            this.addFolderButton.Click += new System.EventHandler(this.addFolderButton_Click);
            // 
            // removeButton
            // 
            this.removeButton.Anchor = System.Windows.Forms.AnchorStyles.Left;
            this.removeButton.AutoSize = true;
            this.removeButton.AutoSizeMode = System.Windows.Forms.AutoSizeMode.GrowAndShrink;
            this.removeButton.Location = new System.Drawing.Point(205, 3);
            this.removeButton.Name = "removeButton";
            this.removeButton.Padding = new System.Windows.Forms.Padding(8, 0, 8, 0);
            this.removeButton.Size = new System.Drawing.Size(85, 26);
            this.removeButton.TabIndex = 2;
            this.removeButton.Text = "Remove";
            this.removeButton.UseVisualStyleBackColor = true;
            // 
            // removeAllButton
            // 
            this.removeAllButton.Anchor = System.Windows.Forms.AnchorStyles.Left;
            this.removeAllButton.AutoSize = true;
            this.removeAllButton.AutoSizeMode = System.Windows.Forms.AutoSizeMode.GrowAndShrink;
            this.removeAllButton.Location = new System.Drawing.Point(296, 3);
            this.removeAllButton.Name = "removeAllButton";
            this.removeAllButton.Padding = new System.Windows.Forms.Padding(8, 0, 8, 0);
            this.removeAllButton.Size = new System.Drawing.Size(103, 26);
            this.removeAllButton.TabIndex = 3;
            this.removeAllButton.Text = "Remove All";
            this.removeAllButton.UseVisualStyleBackColor = true;
            // 
            // labelHint
            // 
            this.labelHint.Anchor = System.Windows.Forms.AnchorStyles.Left;
            this.labelHint.AutoSize = true;
            this.labelHint.ForeColor = System.Drawing.SystemColors.GrayText;
            this.labelHint.Location = new System.Drawing.Point(405, 8);
            this.labelHint.Name = "labelHint";
            this.labelHint.Size = new System.Drawing.Size(192, 16);
            this.labelHint.TabIndex = 4;
            this.labelHint.Text = "Drag and drop .dem files/folder";
            // 
            // bottomOptionsPanel
            // 
            this.bottomOptionsPanel.AutoSize = true;
            this.bottomOptionsPanel.ColumnCount = 3;
            this.bottomOptionsPanel.ColumnStyles.Add(new System.Windows.Forms.ColumnStyle());
            this.bottomOptionsPanel.ColumnStyles.Add(new System.Windows.Forms.ColumnStyle(System.Windows.Forms.SizeType.Percent, 100F));
            this.bottomOptionsPanel.ColumnStyles.Add(new System.Windows.Forms.ColumnStyle());
            this.bottomOptionsPanel.Controls.Add(this.checkUseOutputFolder, 0, 0);
            this.bottomOptionsPanel.Controls.Add(this.outputFolderText, 1, 0);
            this.bottomOptionsPanel.Controls.Add(this.browseOutputButton, 2, 0);
            this.bottomOptionsPanel.Dock = System.Windows.Forms.DockStyle.Fill;
            this.bottomOptionsPanel.Location = new System.Drawing.Point(13, 417);
            this.bottomOptionsPanel.Name = "bottomOptionsPanel";
            this.bottomOptionsPanel.RowCount = 1;
            this.bottomOptionsPanel.RowStyles.Add(new System.Windows.Forms.RowStyle(System.Windows.Forms.SizeType.Percent, 100F));
            this.bottomOptionsPanel.Size = new System.Drawing.Size(994, 32);
            this.bottomOptionsPanel.TabIndex = 2;
            // 
            // checkUseOutputFolder
            // 
            this.checkUseOutputFolder.Anchor = System.Windows.Forms.AnchorStyles.Left;
            this.checkUseOutputFolder.AutoSize = true;
            this.checkUseOutputFolder.Location = new System.Drawing.Point(3, 6);
            this.checkUseOutputFolder.Name = "checkUseOutputFolder";
            this.checkUseOutputFolder.Size = new System.Drawing.Size(133, 20);
            this.checkUseOutputFolder.TabIndex = 0;
            this.checkUseOutputFolder.Text = "Use output folder:";
            this.checkUseOutputFolder.UseVisualStyleBackColor = true;
            this.checkUseOutputFolder.CheckedChanged += new System.EventHandler(this.checkUseOutputFolder_CheckedChanged);
            // 
            // outputFolderText
            // 
            this.outputFolderText.Anchor = System.Windows.Forms.AnchorStyles.Left;
            this.outputFolderText.BackColor = System.Drawing.SystemColors.ControlLightLight;
            this.outputFolderText.Enabled = false;
            this.outputFolderText.Location = new System.Drawing.Point(142, 5);
            this.outputFolderText.Name = "outputFolderText";
            this.outputFolderText.ReadOnly = true;
            this.outputFolderText.Size = new System.Drawing.Size(765, 22);
            this.outputFolderText.TabIndex = 1;
            // 
            // browseOutputButton
            // 
            this.browseOutputButton.Anchor = System.Windows.Forms.AnchorStyles.Right;
            this.browseOutputButton.AutoSize = true;
            this.browseOutputButton.AutoSizeMode = System.Windows.Forms.AutoSizeMode.GrowAndShrink;
            this.browseOutputButton.Enabled = false;
            this.browseOutputButton.Location = new System.Drawing.Point(913, 3);
            this.browseOutputButton.Name = "browseOutputButton";
            this.browseOutputButton.Padding = new System.Windows.Forms.Padding(8, 0, 8, 0);
            this.browseOutputButton.Size = new System.Drawing.Size(78, 26);
            this.browseOutputButton.TabIndex = 2;
            this.browseOutputButton.Text = "Browse";
            this.browseOutputButton.UseVisualStyleBackColor = true;
            this.browseOutputButton.Click += new System.EventHandler(this.browseOutputButton_Click);
            // 
            // bottomControlsPanel
            // 
            this.bottomControlsPanel.AutoSize = true;
            this.bottomControlsPanel.Controls.Add(this.runButton);
            this.bottomControlsPanel.Controls.Add(this.cancelButton);
            this.bottomControlsPanel.Dock = System.Windows.Forms.DockStyle.Fill;
            this.bottomControlsPanel.FlowDirection = System.Windows.Forms.FlowDirection.RightToLeft;
            this.bottomControlsPanel.Location = new System.Drawing.Point(13, 471);
            this.bottomControlsPanel.Name = "bottomControlsPanel";
            this.bottomControlsPanel.Size = new System.Drawing.Size(994, 32);
            this.bottomControlsPanel.TabIndex = 3;
            // 
            // runButton
            // 
            this.runButton.Anchor = System.Windows.Forms.AnchorStyles.Right;
            this.runButton.AutoSizeMode = System.Windows.Forms.AutoSizeMode.GrowAndShrink;
            this.runButton.Enabled = false;
            this.runButton.Location = new System.Drawing.Point(913, 3);
            this.runButton.Name = "runButton";
            this.runButton.Padding = new System.Windows.Forms.Padding(8, 0, 8, 0);
            this.runButton.Size = new System.Drawing.Size(78, 26);
            this.runButton.TabIndex = 1;
            this.runButton.Text = "Run";
            this.runButton.UseVisualStyleBackColor = true;
            // 
            // cancelButton
            // 
            this.cancelButton.Anchor = System.Windows.Forms.AnchorStyles.Right;
            this.cancelButton.AutoSizeMode = System.Windows.Forms.AutoSizeMode.GrowAndShrink;
            this.cancelButton.Enabled = false;
            this.cancelButton.Location = new System.Drawing.Point(829, 3);
            this.cancelButton.Name = "cancelButton";
            this.cancelButton.Padding = new System.Windows.Forms.Padding(8, 0, 8, 0);
            this.cancelButton.Size = new System.Drawing.Size(78, 26);
            this.cancelButton.TabIndex = 0;
            this.cancelButton.Text = "Cancel";
            this.cancelButton.UseVisualStyleBackColor = true;
            // 
            // demosListView
            // 
            this.demosListView.AllowDrop = true;
            this.demosListView.Columns.AddRange(new System.Windows.Forms.ColumnHeader[] {
            this.Status,
            this.File,
            this.Details});
            this.demosListView.ContextMenuStrip = this.contextMenuStrip1;
            this.demosListView.Dock = System.Windows.Forms.DockStyle.Fill;
            this.demosListView.FullRowSelect = true;
            this.demosListView.GridLines = true;
            this.demosListView.HideSelection = false;
            this.demosListView.Location = new System.Drawing.Point(13, 89);
            this.demosListView.Name = "demosListView";
            this.demosListView.Size = new System.Drawing.Size(994, 322);
            this.demosListView.TabIndex = 4;
            this.demosListView.UseCompatibleStateImageBehavior = false;
            this.demosListView.View = System.Windows.Forms.View.Details;
            // 
            // Status
            // 
            this.Status.Text = "Status";
            this.Status.Width = 130;
            // 
            // File
            // 
            this.File.Text = "File";
            this.File.Width = 220;
            // 
            // Details
            // 
            this.Details.Text = "Details";
            this.Details.Width = 260;
            // 
            // contextMenuStrip1
            // 
            this.contextMenuStrip1.ImageScalingSize = new System.Drawing.Size(20, 20);
            this.contextMenuStrip1.Name = "contextMenuStrip1";
            this.contextMenuStrip1.Size = new System.Drawing.Size(61, 4);
            this.contextMenuStrip1.Text = "Show in explorer";
            // 
            // summaryLabel
            // 
            this.summaryLabel.AutoSize = true;
            this.summaryLabel.Dock = System.Windows.Forms.DockStyle.Fill;
            this.summaryLabel.Location = new System.Drawing.Point(13, 452);
            this.summaryLabel.Name = "summaryLabel";
            this.summaryLabel.Size = new System.Drawing.Size(994, 16);
            this.summaryLabel.TabIndex = 5;
            // 
            // openFileDialog1
            // 
            this.openFileDialog1.FileName = "openFileDialog1";
            this.openFileDialog1.Filter = "CS2 Demo Files (*.dem)|*.dem";
            this.openFileDialog1.Multiselect = true;
            // 
            // Cs2DemoUpgradeForm
            // 
            this.ClientSize = new System.Drawing.Size(1020, 516);
            this.Controls.Add(this.rootPanel);
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.MaximizeBox = false;
            this.MinimizeBox = false;
            this.MinimumSize = new System.Drawing.Size(560, 380);
            this.Name = "Cs2DemoUpgradeForm";
            this.StartPosition = System.Windows.Forms.FormStartPosition.CenterParent;
            this.Text = "CS2 Demo Upgrade";
            this.rootPanel.ResumeLayout(false);
            this.rootPanel.PerformLayout();
            this.tableLayoutPanel1.ResumeLayout(false);
            this.tableLayoutPanel1.PerformLayout();
            this.topBarPanel.ResumeLayout(false);
            this.topBarPanel.PerformLayout();
            this.topControlsPanel.ResumeLayout(false);
            this.topControlsPanel.PerformLayout();
            this.bottomOptionsPanel.ResumeLayout(false);
            this.bottomOptionsPanel.PerformLayout();
            this.bottomControlsPanel.ResumeLayout(false);
            this.ResumeLayout(false);

        }
        private System.Windows.Forms.FlowLayoutPanel topControlsPanel;
        private System.Windows.Forms.TableLayoutPanel bottomOptionsPanel;
        private System.Windows.Forms.FlowLayoutPanel bottomControlsPanel;
        private System.Windows.Forms.TableLayoutPanel tableLayoutPanel1;
        private System.Windows.Forms.LinkLabel linkGithub;
        private System.Windows.Forms.FlowLayoutPanel topBarPanel;
        private System.Windows.Forms.Label labelVersion;
        private System.Windows.Forms.Button buttonUpdate;
        private System.Windows.Forms.Label labelUpdateStatus;
        private System.Windows.Forms.Button addFilesButton;
        private System.Windows.Forms.Button addFolderButton;
        private System.Windows.Forms.Button removeButton;
        private System.Windows.Forms.Button removeAllButton;
        private System.Windows.Forms.Label labelHint;
        private System.Windows.Forms.ListView demosListView;
        private System.Windows.Forms.ColumnHeader File;
        private System.Windows.Forms.ColumnHeader Status;
        private System.Windows.Forms.ColumnHeader Details;
        private System.Windows.Forms.CheckBox checkUseOutputFolder;
        private System.Windows.Forms.TextBox outputFolderText;
        private System.Windows.Forms.Button browseOutputButton;
        private System.Windows.Forms.Label summaryLabel;
        private System.Windows.Forms.Button runButton;
        private System.Windows.Forms.Button cancelButton;
        private System.Windows.Forms.ContextMenuStrip contextMenuStrip1;
        private System.ComponentModel.IContainer components;
        private System.Windows.Forms.OpenFileDialog openFileDialog1;
        private System.Windows.Forms.FolderBrowserDialog inputFolderBrowserDialog;
        private System.Windows.Forms.FolderBrowserDialog outputFolderBrowserDialog;
    }
}
