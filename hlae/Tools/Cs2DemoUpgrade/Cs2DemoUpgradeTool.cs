using System.Windows.Forms;

namespace AfxGui.Tools.Cs2DemoUpgrade
{
    internal static class Cs2DemoUpgradeTool
    {
        private static Cs2DemoUpgradeForm s_Form;
        public static void Open(IWin32Window owner)
        {
            var program = new Cs2DemoUpgradeMain();
            if (!program.IsInstalled())
            {
                using (var prompt = new DownloadDialog(program))
                {
                    if (prompt.ShowDialog(owner) != DialogResult.OK) return;
                }
            }

            if (s_Form == null || s_Form.IsDisposed)
            {
                s_Form = new Cs2DemoUpgradeForm(program);
                s_Form.Show(owner);
            }
            else
            {
                s_Form.Activate();
            }
        }
    }
}
