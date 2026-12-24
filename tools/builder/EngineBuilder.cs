using System;
using System.Diagnostics;
using System.IO;
using System.Reflection;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Text;
using System.Text.RegularExpressions;
using System.Threading.Tasks;
using System.Web.Script.Serialization;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using System.Windows.Interop;
using System.Windows.Markup;
using System.Windows.Media;
using System.Windows.Shapes;
using System.Windows.Threading;
using Path = System.IO.Path;

internal sealed class EngineBuilder
{
    private const string PreferredPython = @"C:\Python314\python.exe";
    private static readonly Regex Phase = new Regex(
        @"^(Hash inputs|Configure CMake|Build with Ninja|Recheck inputs|Package FoC)\s+\[[#-]+\]\s+(\d+)%\s*(\d+/\d+)?\s*$");

    private const string DefaultVS = @"C:\Program Files\Microsoft Visual Studio\18\Community";
    private string studio = DefaultVS;
    private readonly string root;
    private readonly string records;
    private readonly Window window;
    private readonly TextBox log;
    private readonly ProgressBar progress;
    private readonly Stopwatch elapsed = new Stopwatch();
    private readonly DispatcherTimer timer = new DispatcherTimer();
    private string logFolder;
    private string lastPhase;
    private bool busy;

    [DllImport("dwmapi.dll")]
    private static extern int DwmSetWindowAttribute(IntPtr handle, int attribute, ref int value, int size);

    [STAThread]
    public static void Main()
    {
        try
        {
            var app = new Application();
            var builder = new EngineBuilder(new DirectoryInfo(AppDomain.CurrentDomain.BaseDirectory).Parent.FullName);
            app.Run(builder.window);
        }
        catch (Exception error)
        {
            MessageBox.Show(error.GetBaseException().Message + "\n\nYou can still run Build-Engine.bat.",
                "Engine Builder", MessageBoxButton.OK, MessageBoxImage.Error);
        }
    }

    private T Find<T>(string name) where T : class { return (T)window.FindName(name); }
    private bool Selected(string name) { return Find<RadioButton>(name).IsChecked == true; }
    private string Output
    {
        get { return Selected("DropIn") ? @"build\drop-in\StarWarsG.exe" : @"build\native\starwars_engine.exe"; }
    }

    internal EngineBuilder(string directory)
    {
        root = directory;
        records = Path.Combine(root, @"build\records");
        using (var xaml = Assembly.GetExecutingAssembly().GetManifestResourceStream("Console.xaml"))
            window = (Window)XamlReader.Load(xaml);
        window.Height = Math.Min(window.Height, SystemParameters.WorkArea.Height);
        window.Width = Math.Min(window.Width, SystemParameters.WorkArea.Width);
        var emblem = Find<System.Windows.Shapes.Path>("Insignia");
        window.Icon = new DrawingImage(new GeometryDrawing(emblem.Fill, null, emblem.Data));
        window.SourceInitialized += delegate {
            int dark = 1;
            DwmSetWindowAttribute(new WindowInteropHelper(window).Handle, 20, ref dark, sizeof(int));
        };
        log = Find<TextBox>("Log");
        progress = Find<ProgressBar>("Progress");
        timer.Interval = TimeSpan.FromMilliseconds(250);
        timer.Tick += delegate { UpdateClock(); };
        Find<RadioButton>("DropIn").Checked += delegate { ChangeTarget(); };
        Find<RadioButton>("Native").Checked += delegate { ChangeTarget(); };
        Find<Button>("Toolchain").Click += delegate {
            using (var browser = new System.Windows.Forms.FolderBrowserDialog {
                Description = "Choose the Visual Studio installation folder containing VC and Common7.",
                SelectedPath = studio, ShowNewFolderButton = false
            })
            {
                if (browser.ShowDialog() != System.Windows.Forms.DialogResult.OK) return;
                string selected = browser.SelectedPath;
                if (!File.Exists(Path.Combine(selected, @"VC\Auxiliary\Build\vcvars64.bat")))
                {
                    MessageBox.Show(window, "Choose a Visual Studio folder with the x64 C++ build tools installed.",
                        "Missing vcvars64.bat", MessageBoxButton.OK, MessageBoxImage.Warning);
                    return;
                }
                studio = selected;
                ChangeTarget();
            }
        };
        Find<Button>("Build").Click += delegate { StartBuild(); };
        Find<Button>("Open").Click += delegate { OpenFolder(Path.GetDirectoryName(Path.Combine(root, Output))); };
        Find<Button>("Logs").Click += delegate { OpenFolder(logFolder); };
        Find<Button>("Copy").Click += async delegate {
            try
            {
                Clipboard.SetText(log.Text);
                Find<TextBlock>("CopyLabel").Text = "Copied";
                await Task.Delay(1500);
                Find<TextBlock>("CopyLabel").Text = "Copy log";
            }
            catch (ExternalException) { Write("Clipboard is busy. Try Copy log again."); }
        };
        window.KeyDown += delegate(object sender, KeyEventArgs e) {
            if (e.Key == Key.F5 && !e.IsRepeat) StartBuild();
        };
        // The Python parent owns the build lock. Killing it alone can leave Ninja running.
        window.Closing += delegate(object sender, System.ComponentModel.CancelEventArgs e) {
            if (!busy) return;
            e.Cancel = true;
            MessageBox.Show(window, "A build is running. Minimize this window or wait for it to finish.",
                "Engine Builder", MessageBoxButton.OK, MessageBoxImage.Information);
        };
        ChangeTarget();
    }

    private void UpdateClock()
    {
        Find<TextBlock>("Clock").Text = string.Format("{0:00}:{1:00}",
            (int)elapsed.Elapsed.TotalMinutes, elapsed.Elapsed.Seconds);
    }

    private void OpenFolder(string folder)
    {
        try { Process.Start(new ProcessStartInfo(folder) { UseShellExecute = true }); }
        catch (Exception error) { Write("Cannot open folder. " + error.Message); }
    }

    private void Status(string text, Brush color, int percent)
    {
        Find<TextBlock>("Status").Text = text;
        Find<Ellipse>("Light").Fill = progress.Foreground = color;
        progress.Value = percent;
    }

    private void Write(string text)
    {
        log.AppendText(text + Environment.NewLine);
        log.ScrollToEnd();
    }

    private void ChangeTarget()
    {
        elapsed.Reset();
        UpdateClock();
        Status("Ready to build", (Brush)window.Resources["Cyan"], 0);
        logFolder = records;
        log.Clear();
        string edition = studio == DefaultVS ? "Visual Studio 18 Community" : "Visual Studio / " + Path.GetFileName(studio);
        Find<TextBlock>("Studio").Text = edition;
        Find<Button>("Toolchain").ToolTip = "Choose Visual Studio folder\n" + studio;
        Write("Windows x64  /  RelWithDebInfo");
        Write("CMake + Ninja  /  " + edition);
        Write("");
        Write(Selected("DropIn") ? "Build and verify a StarWarsG.exe copy."
                                 : "Build the native engine and symbols only.");
        Write(Selected("DropIn") ? "The installed game stays untouched." : "The existing drop-in stays untouched.");
        RefreshFiles();
    }

    private void RefreshFiles()
    {
        var file = new FileInfo(Path.Combine(root, Output));
        Find<TextBlock>("Destination").Text = Output;
        Find<TextBlock>("FileInfo").Text = file.Exists
            ? string.Format("On disk   {0:N1} MiB    /    Modified {1:g}", file.Length / 1048576.0, file.LastWriteTime)
            : "No executable in this folder yet.";
        Find<Button>("Open").IsEnabled = Directory.Exists(file.DirectoryName);
        Find<Button>("Logs").IsEnabled = Directory.Exists(logFolder);
        Find<Button>("Logs").ToolTip = logFolder;
    }

    private void Receive(string line)
    {
        var match = Phase.Match(line);
        if (match.Success)
        {
            string phase = match.Groups[1].Value;
            int percent = int.Parse(match.Groups[2].Value);
            if (lastPhase != phase)
            {
                lastPhase = phase;
                Write(phase + "...");
            }
            if (percent == 100) Write("  Complete");
            string counts = match.Groups[3].Value;
            Status(phase + "   " + percent + "%" + (counts.Length == 0 ? "" : "   " + counts),
                (Brush)window.Resources["Gold"], percent);
        }
        else if (line.StartsWith("configure: ") || line.StartsWith("compile: "))
        {
            logFolder = Path.GetDirectoryName(line.Substring(line.IndexOf(' ') + 1));
            RefreshFiles();
            Write("  " + line.Substring(line.IndexOf(' ') + 1).Replace(root + "\\", ""));
        }
        else
        {
            if (line.StartsWith("Hashing the executable"))
                Status("Verifying files", (Brush)window.Resources["Gold"], 0);
            Write(line.Replace(root + "\\", ""));
        }
    }

    private async void StartBuild()
    {
        if (busy) return;
        busy = true;
        bool dropIn = Selected("DropIn");
        int jobs = Selected("Four") ? 4 : Selected("Two") ? 2 : 1;
        string output = Path.Combine(root, Output);
        Find<StackPanel>("Settings").IsEnabled = Find<Button>("Build").IsEnabled = false;
        Find<TextBlock>("BuildLabel").Text = "Building...";
        log.Clear();
        logFolder = null;
        lastPhase = null;
        RefreshFiles();
        Write(string.Format("Building {0} with {1} parallel job{2}", Output, jobs, jobs == 1 ? "" : "s"));
        Status("Preparing toolchain", (Brush)window.Resources["Gold"], 0);
        elapsed.Restart();
        UpdateClock();
        timer.Start();
        try
        {
            string hash = await Task.Run(() => RunBuild(jobs, dropIn, output));
            Write("SHA-256  " + hash);
            Write("Verified " + Output);
            if (dropIn) Write("Back up the original StarWarsG.exe before copying the new file to corruption.");
            Status("Build verified", Brushes.Aquamarine, 100);
        }
        catch (Exception error)
        {
            Write("Build failed. " + error.Message);
            Status("Build failed", Brushes.LightSalmon, 0);
        }
        finally
        {
            elapsed.Stop();
            timer.Stop();
            UpdateClock();
            busy = false;
            Find<StackPanel>("Settings").IsEnabled = Find<Button>("Build").IsEnabled = true;
            Find<TextBlock>("BuildLabel").Text = "Build engine";
            RefreshFiles();
        }
    }

    private string RunBuild(int jobs, bool dropIn, string output)
    {
        string python = File.Exists(PreferredPython) ? PreferredPython : "python.exe";
        string arguments = @"-B -u tools\build_fork.py --jobs " + jobs + " --progress" + (dropIn ? " --drop-in" : "");
        if (studio != DefaultVS) arguments += " --vs-root \"" + studio + "\"";
        var start = new ProcessStartInfo(python, arguments) {
            WorkingDirectory = root, UseShellExecute = false, CreateNoWindow = true,
            RedirectStandardOutput = true, RedirectStandardError = true,
            StandardOutputEncoding = Encoding.UTF8, StandardErrorEncoding = Encoding.UTF8
        };
        start.EnvironmentVariables["PYTHONIOENCODING"] = "utf-8";
        string record = null;
        using (var child = Process.Start(start))
        {
            var errors = child.StandardError.ReadToEndAsync();
            string line;
            while ((line = child.StandardOutput.ReadLine()) != null)
            {
                if (line.StartsWith("Record: ")) record = line.Substring(8);
                window.Dispatcher.Invoke(new Action<string>(Receive), line);
            }
            child.WaitForExit();
            if (child.ExitCode == 0 && !string.IsNullOrWhiteSpace(errors.Result))
                window.Dispatcher.Invoke(new Action<string>(Write), errors.Result.Trim());
            if (child.ExitCode != 0)
            {
                string message = errors.Result.Trim();
                if (message.Length == 0) message = "See the build log above.";
                throw new InvalidOperationException(message + " (exit " + child.ExitCode + ")");
            }
        }

        // A previous drop-in can survive a failed build. Only trust this run's record.
        if (record == null || !File.Exists(record))
            throw new InvalidDataException("The builder did not return a build record.");
        var result = new JavaScriptSerializer().Deserialize<BuildRecord>(File.ReadAllText(record));
        string expected;
        if (result == null || !result.source_unchanged || result.artifacts == null ||
            !result.artifacts.TryGetValue("starwars_engine.exe", out expected))
            throw new InvalidDataException("The build record does not verify the source and engine.");
        using (var sha = SHA256.Create())
        using (var stream = File.OpenRead(output))
        {
            string hash = BitConverter.ToString(sha.ComputeHash(stream)).Replace("-", "").ToLowerInvariant();
            if (!string.Equals(hash, expected, StringComparison.OrdinalIgnoreCase))
                throw new InvalidDataException("The output differs from the build record. Rebuild before using it.");
            return hash;
        }
    }

    private sealed class BuildRecord
    {
        public bool source_unchanged { get; set; }
        public System.Collections.Generic.Dictionary<string, string> artifacts { get; set; }
    }
}
