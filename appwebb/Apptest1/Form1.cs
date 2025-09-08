using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using static System.Net.Mime.MediaTypeNames;

namespace Apptest1
{
    public partial class Form1 : Form
    {
        public Form1()
        {
            InitializeComponent();
        }

        private void button1_Click(object sender, EventArgs e)
        {
             String  text2g  = this.textBox1.Text;

            Console.WriteLine(text2g);
            MessageBox.Show(text2g);


            String text5g = this.textBox2.Text;

            Console.WriteLine(text5g);
            MessageBox.Show(text5g);


            String text6g = this.textBox3.Text;

            Console.WriteLine(text6g);
            MessageBox.Show(text6g);
            SaveFileDialog saveFileDialog1 = new SaveFileDialog();
            saveFileDialog1.Filter = "Text files (*.txt)|*.txt|All files (*.*)|*.*";
            saveFileDialog1.DefaultExt = text2g +   " "  + text5g + " " + text6g;

            saveFileDialog1.FileName = "MyData";
            saveFileDialog1.Title = "Save Data File";
            if (saveFileDialog1.ShowDialog() == DialogResult.OK)
            {
                MessageBox.Show(saveFileDialog1.FileName);
            }


        }

        private void button2_Click(object sender, EventArgs e)
        {
            //this.Dispose();
            MessageBox.Show("Fin de programme");
            Environment.Exit(0);
        }
    }
}
