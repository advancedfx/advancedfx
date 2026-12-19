namespace AfxGui.Tools.Cs2DemoUpgrade
{
    partial class DownloadDialog
    {
        private System.ComponentModel.IContainer components = null;

        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer generated code

        private void InitializeComponent()
        {
            this.layout = new System.Windows.Forms.TableLayoutPanel();
            this.labelMessage = new System.Windows.Forms.Label();
            this.buttonPanel = new System.Windows.Forms.FlowLayoutPanel();
            this.buttonCancel = new System.Windows.Forms.Button();
            this.buttonDownload = new System.Windows.Forms.Button();
            this.labelStatus = new System.Windows.Forms.Label();
            this.labelPath = new System.Windows.Forms.Label();
            this.linkRepo = new System.Windows.Forms.LinkLabel();
            this.layout.SuspendLayout();
            this.buttonPanel.SuspendLayout();
            this.SuspendLayout();
            // 
            // layout
            // 
            this.layout.ColumnCount = 1;
            this.layout.ColumnStyles.Add(new System.Windows.Forms.ColumnStyle(System.Windows.Forms.SizeType.Percent, 100F));
            this.layout.Controls.Add(this.labelMessage, 0, 0);
            this.layout.Controls.Add(this.buttonPanel, 0, 4);
            this.layout.Controls.Add(this.labelStatus, 0, 3);
            this.layout.Controls.Add(this.labelPath, 0, 1);
            this.layout.Controls.Add(this.linkRepo, 0, 2);
            this.layout.Dock = System.Windows.Forms.DockStyle.Fill;
            this.layout.Location = new System.Drawing.Point(0, 0);
            this.layout.Margin = new System.Windows.Forms.Padding(4);
            this.layout.Name = "layout";
            this.layout.Padding = new System.Windows.Forms.Padding(19, 17, 19, 15);
            this.layout.RowCount = 5;
            this.layout.RowStyles.Add(new System.Windows.Forms.RowStyle());
            this.layout.RowStyles.Add(new System.Windows.Forms.RowStyle());
            this.layout.RowStyles.Add(new System.Windows.Forms.RowStyle());
            this.layout.RowStyles.Add(new System.Windows.Forms.RowStyle(System.Windows.Forms.SizeType.Percent, 100F));
            this.layout.RowStyles.Add(new System.Windows.Forms.RowStyle());
            this.layout.Size = new System.Drawing.Size(608, 265);
            this.layout.TabIndex = 0;
            // 
            // labelMessage
            // 
            this.labelMessage.AutoSize = true;
            this.labelMessage.Location = new System.Drawing.Point(19, 17);
            this.labelMessage.Margin = new System.Windows.Forms.Padding(0, 0, 0, 7);
            this.labelMessage.MaximumSize = new System.Drawing.Size(611, 0);
            this.labelMessage.Name = "labelMessage";
            this.labelMessage.Size = new System.Drawing.Size(377, 48);
            this.labelMessage.TabIndex = 0;
            this.labelMessage.Text = "CS2 Demo Upgrade is a third-party tool licensed under GPLv3.\r\n\r\nDownload the late" +
    "st release and install it to:";
            // 
            // buttonPanel
            // 
            this.buttonPanel.Controls.Add(this.buttonCancel);
            this.buttonPanel.Controls.Add(this.buttonDownload);
            this.buttonPanel.Dock = System.Windows.Forms.DockStyle.Fill;
            this.buttonPanel.FlowDirection = System.Windows.Forms.FlowDirection.RightToLeft;
            this.buttonPanel.Location = new System.Drawing.Point(19, 218);
            this.buttonPanel.Margin = new System.Windows.Forms.Padding(0);
            this.buttonPanel.Name = "buttonPanel";
            this.buttonPanel.Size = new System.Drawing.Size(570, 32);
            this.buttonPanel.TabIndex = 4;
            // 
            // buttonCancel
            // 
            this.buttonCancel.DialogResult = System.Windows.Forms.DialogResult.Cancel;
            this.buttonCancel.Location = new System.Drawing.Point(458, 0);
            this.buttonCancel.Margin = new System.Windows.Forms.Padding(8, 0, 0, 0);
            this.buttonCancel.Name = "buttonCancel";
            this.buttonCancel.Size = new System.Drawing.Size(112, 32);
            this.buttonCancel.TabIndex = 1;
            this.buttonCancel.Text = "Cancel";
            this.buttonCancel.UseVisualStyleBackColor = true;
            this.buttonCancel.Click += new System.EventHandler(this.CancelButton_Click);
            // 
            // buttonDownload
            // 
            this.buttonDownload.Location = new System.Drawing.Point(338, 0);
            this.buttonDownload.Margin = new System.Windows.Forms.Padding(0);
            this.buttonDownload.Name = "buttonDownload";
            this.buttonDownload.Size = new System.Drawing.Size(112, 32);
            this.buttonDownload.TabIndex = 0;
            this.buttonDownload.Text = "Download";
            this.buttonDownload.UseVisualStyleBackColor = true;
            this.buttonDownload.Click += new System.EventHandler(this.DownloadButton_Click);
            // 
            // labelStatus
            // 
            this.labelStatus.AutoSize = true;
            this.labelStatus.ForeColor = System.Drawing.SystemColors.GrayText;
            this.labelStatus.Location = new System.Drawing.Point(19, 128);
            this.labelStatus.Margin = new System.Windows.Forms.Padding(0, 0, 0, 10);
            this.labelStatus.MaximumSize = new System.Drawing.Size(611, 0);
            this.labelStatus.Name = "labelStatus";
            this.labelStatus.Size = new System.Drawing.Size(0, 16);
            this.labelStatus.TabIndex = 3;
            // 
            // labelPath
            // 
            this.labelPath.AutoSize = true;
            this.labelPath.Location = new System.Drawing.Point(19, 72);
            this.labelPath.Margin = new System.Windows.Forms.Padding(0, 0, 0, 12);
            this.labelPath.MaximumSize = new System.Drawing.Size(611, 0);
            this.labelPath.Name = "labelPath";
            this.labelPath.Size = new System.Drawing.Size(253, 16);
            this.labelPath.TabIndex = 1;
            this.labelPath.Text = "%APPDATA%\\HLAE\\cs2-demo-upgrade";
            // 
            // linkRepo
            // 
            this.linkRepo.AutoSize = true;
            this.linkRepo.Location = new System.Drawing.Point(19, 100);
            this.linkRepo.Margin = new System.Windows.Forms.Padding(0, 0, 0, 12);
            this.linkRepo.MaximumSize = new System.Drawing.Size(611, 0);
            this.linkRepo.Name = "linkRepo";
            this.linkRepo.Size = new System.Drawing.Size(356, 16);
            this.linkRepo.TabIndex = 2;
            this.linkRepo.TabStop = true;
            this.linkRepo.Text = "Source: https://github.com/ChetdeJong/cs2-demo-upgrade";
            this.linkRepo.LinkClicked += new System.Windows.Forms.LinkLabelLinkClickedEventHandler(this.LinkRepo_LinkClicked);
            // 
            // DownloadDialog
            // 
            this.AcceptButton = this.buttonDownload;
            this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.CancelButton = this.buttonCancel;
            this.ClientSize = new System.Drawing.Size(608, 265);
            this.Controls.Add(this.layout);
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedDialog;
            this.Margin = new System.Windows.Forms.Padding(4);
            this.MaximizeBox = false;
            this.MinimizeBox = false;
            this.Name = "DownloadDialog";
            this.ShowInTaskbar = false;
            this.StartPosition = System.Windows.Forms.FormStartPosition.CenterParent;
            this.Text = "CS2 Demo Upgrade";
            this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.DownloadDialog_FormClosing);
            this.layout.ResumeLayout(false);
            this.layout.PerformLayout();
            this.buttonPanel.ResumeLayout(false);
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.TableLayoutPanel layout;
        private System.Windows.Forms.Label labelMessage;
        private System.Windows.Forms.Label labelPath;
        private System.Windows.Forms.LinkLabel linkRepo;
        private System.Windows.Forms.Label labelStatus;
        private System.Windows.Forms.FlowLayoutPanel buttonPanel;
        private System.Windows.Forms.Button buttonCancel;
        private System.Windows.Forms.Button buttonDownload;
    }
}
