using System.Windows.Forms;

namespace AfxGui.Tools.Cs2DemoUpgrade
{
    internal static class Cs2DemoUpgradeTool
    {
        public static void Open(IWin32Window owner)
        {
            var program = new Cs2DemoUpgradeMain();
            if (!program.IsInstalled())
            {
                using (var prompt = new DownloadDialog(program))
                {
                    prompt.ShowDialog(owner);
                }
            }

            // TODO
        }
    }
}
