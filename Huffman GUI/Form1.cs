using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.Diagnostics;
using System.IO;


namespace Huffman_GUI
{
    public partial class Form1 : Form
    {
        string exePath = @"C:\Users\Asus\source\repos\Huffman-Compression\HuffmanCompression\x64\Debug\Project1.exe";
        public Form1()
        {
            InitializeComponent();
        }

        private void btnBrowse_Click(object sender, EventArgs e)
        {
            OpenFileDialog dialog = new OpenFileDialog();
            if (dialog.ShowDialog() == DialogResult.OK)
            { txtFilePath.Text = dialog.FileName;
            }
        
        }

        private void Form1_Load(object sender, EventArgs e)
        {

        }

        private void button2_Click(object sender, EventArgs e)
        {
            try
            {
                string input = txtFilePath.Text;

                if (!File.Exists(input))
                {
                    txtStatus.Text = "Please select a valid file.";
                    return;
                }

                if (!Directory.Exists(txtOutputPath.Text))
                {
                    txtStatus.Text = "Please select an output folder.";
                    return;
                }

                string output = Path.Combine(
                    txtOutputPath.Text,
                    Path.GetFileNameWithoutExtension(input)
                );

                ProcessStartInfo info = new ProcessStartInfo();

                info.FileName = exePath;
                info.Arguments = "decompress \"" + input + "\" \"" + output + "\"";
                info.UseShellExecute = false;
                info.CreateNoWindow = true;
                info.RedirectStandardOutput = true;
                info.RedirectStandardError = true;

                using (Process process = Process.Start(info))
                {
                    var outputTask = process.StandardOutput.ReadToEndAsync();
                    var errorTask = process.StandardError.ReadToEndAsync();

                    process.WaitForExit();

                    txtStatus.Text = outputTask.Result + errorTask.Result;
                }
            }
            catch (Exception ex)
            {
                txtStatus.Text = ex.Message;
            }
        }

        private void label1_Click(object sender, EventArgs e)
        {

        }

        private void button1_Click(object sender, EventArgs e)
        {
            FolderBrowserDialog dialog = new FolderBrowserDialog();

            if (dialog.ShowDialog() == DialogResult.OK)
            {
                txtOutputPath.Text = dialog.SelectedPath;
            }
        }

        private void btnCompress_Click(object sender, EventArgs e)
        {
            try
            {
                string input = txtFilePath.Text;
                string folder = txtOutputPath.Text;

                if (!File.Exists(input))
                {
                    txtStatus.Text = "Please select a valid file.";
                    return;
                }

                if (!Directory.Exists(folder))
                {
                    txtStatus.Text = "Please select an output folder.";
                    return;
                }

                string comFile = input + ".com";
                string codFile = input + ".cod";

                string newCom = Path.Combine(folder, Path.GetFileName(comFile));
                string newCod = Path.Combine(folder, Path.GetFileName(codFile));

                bool sameFolder = string.Equals(
                    Path.GetFullPath(comFile),
                    Path.GetFullPath(newCom),
                    StringComparison.OrdinalIgnoreCase
                );

                if (File.Exists(comFile) || File.Exists(codFile) ||
                    File.Exists(newCom) || File.Exists(newCod))
                {
                    txtStatus.Text = "Output files already exist.";
                    return;
                }

                ProcessStartInfo info = new ProcessStartInfo();

                info.FileName = exePath;
                info.Arguments = "compress \"" + input + "\"";
                info.UseShellExecute = false;
                info.CreateNoWindow = true;
                info.RedirectStandardOutput = true;
                info.RedirectStandardError = true;

                using (Process process = Process.Start(info))
                {
                    var outputTask = process.StandardOutput.ReadToEndAsync();
                    var errorTask = process.StandardError.ReadToEndAsync();

                    process.WaitForExit();

                    txtStatus.Text = outputTask.Result + errorTask.Result;

                    if (process.ExitCode != 0)
                    {
                        return;
                    }

                    if (!sameFolder)
                    {
                        File.Move(comFile, newCom);

                        try
                        {
                            File.Move(codFile, newCod);
                        }
                        catch
                        {
                            File.Move(newCom, comFile);
                            throw;
                        }
                    }

                    txtStatus.Text =
                        "Compression successful!" +
                        Environment.NewLine +
                        "Saved to: " + folder;
                }
            }
            catch (Exception ex)
            {
                txtStatus.Text = ex.Message;
            }
        }
    }
}
