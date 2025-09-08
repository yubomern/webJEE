using System;
using System.Net;

class HostMi
{
    private static string strHostname { get; set; }

    public void setHosting()
    {
        strHostname = Dns.GetHostName();
        Console.WriteLine("Host name machine: " + strHostname);
        try
        {
            IPHostEntry entry = Dns.GetHostEntry(strHostname);
            IPAddress[] address = entry.AddressList;
            Console.WriteLine("Number of IP addresses: " + address.Length);

            // Loop through all the IP addresses
            for (int i = 0; i < address.Length; i++)
            {
                Console.WriteLine("IP address {0}: {1}", i + 1, address[i].ToString());
            }
            Console.ReadLine();
        }
        catch (Exception ex)
        {
            Console.WriteLine(ex.ToString());
        }
    }
}

class App
{
    static int calculeteSum(int a, int b)
    {
        return a + b;
    }

    public delegate int myDelegate(int num1, int num2);

    public static void Main(string[] args)
    {
        HostMi host = new HostMi();
        host.setHosting();

        Console.WriteLine("Hello World!");

        // Using delegate to calculate the sum
        myDelegate d = new myDelegate(calculeteSum);
        int res = d(12, 25);
        Console.WriteLine("Sum result: " + res);
    }
}
