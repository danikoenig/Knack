// Messung (kein Pass/Fail): Aliasing und Inter-Sample-Peaks von Knack. Aufruf: AnalysisTest
#include "../Source/Engine.h"
#include <cstdio>

static const double SR = 48000.0;

static double aliasDb (bool hq, float clip, float shape, float amp)
{
    const int N = 8192, b = 127;   // b teilerfremd zu N: Alias-Bins fallen nie auf Harmonische
    const double f = b * SR / N;
    KnackEngine e; e.prepare (SR, 512, 1);
    KnackParams p; p.clip = clip; p.shape = shape; p.hq = hq; p.mix = 1.0f; p.outputDb = 0.0f;
    const int pre = 20 * 512, total = pre + N + 2048;
    std::vector<float> out ((size_t) total);
    juce::AudioBuffer<float> buf (1, 512);
    for (int s = 0; s < total; s += 512)
    {
        for (int i = 0; i < 512; ++i) buf.setSample (0, i, amp * (float) std::sin (2.0 * 3.14159265358979 * f * (double) (s + i) / SR));
        e.process (buf, p);
        for (int i = 0; i < 512 && s + i < total; ++i) out[(size_t) (s + i)] = buf.getSample (0, i);
    }
    const int L = e.getLatencySamples (hq);
    // Fenster: ganzzahlige Perioden ab einem Offset, dann FFT
    juce::dsp::FFT fft (13);
    std::vector<float> d ((size_t) N * 2, 0.0f);
    const int start = pre + L - L; // Ausgang beginnt ohnehin verzoegert; Periodizitaet reicht
    for (int i = 0; i < N; ++i) d[(size_t) i] = out[(size_t) (start + i)];
    fft.performFrequencyOnlyForwardTransform (d.data());
    std::vector<bool> harm ((size_t) N / 2 + 1, false);
    for (int n = 1; n * b <= N / 2; ++n) harm[(size_t) (n * b)] = true;
    double eh = 0, ea = 0;
    for (int k = 1; k <= N / 2; ++k) { const double m = d[(size_t) k] * d[(size_t) k]; if (harm[(size_t) k]) eh += m; else ea += m; }
    return 10.0 * std::log10 (ea / eh);
}

static double truePeakDb (bool hq, float clip, float shape, double f)
{
    KnackEngine e; e.prepare (SR, 512, 1);
    KnackParams p; p.clip = clip; p.shape = shape; p.hq = hq; p.outputDb = 0.0f;
    const int total = 40 * 512;
    std::vector<float> out ((size_t) total);
    juce::AudioBuffer<float> buf (1, 512);
    for (int s = 0; s < total; s += 512)
    {
        for (int i = 0; i < 512; ++i) buf.setSample (0, i, 0.9f * (float) std::sin (2.0 * 3.14159265358979 * f * (double) (s + i) / SR));
        e.process (buf, p);
        for (int i = 0; i < 512; ++i) out[(size_t) (s + i)] = buf.getSample (0, i);
    }
    // 8x-Interpolation mit Hann-gefenstertem sinc (64 Taps pro Seite)
    double mx = 0;
    for (int i = 4000; i < total - 4000; ++i)
        for (int ph = 1; ph < 8; ++ph)
        {
            const double t = ph / 8.0; double v = 0;
            for (int k = -32; k <= 32; ++k)
            {
                const double x = k - t; const double s = std::abs (x) < 1e-9 ? 1.0 : std::sin (3.14159265358979 * x) / (3.14159265358979 * x);
                v += out[(size_t) (i + k)] * s * (0.5 + 0.5 * std::cos (3.14159265358979 * x / 33.0));
            }
            mx = std::max (mx, std::abs (v));
        }
    return 20.0 * std::log10 (mx);
}

int main()
{
    std::printf("Aliasing (Summe nicht-harmonischer Bins relativ zu harmonischen, dB), f = 744 Hz\n");
    for (float shape : { 0.0f, 0.5f, 1.0f })
        for (float clip : { 0.5f, 1.0f })
            std::printf("  shape %.1f clip %.1f   HQ aus %7.1f dB   HQ an %7.1f dB\n", shape, clip, aliasDb (false, clip, shape, 0.5f), aliasDb (true, clip, shape, 0.5f));
    std::printf("\nTrue Peak am Ausgang (OUT 0 dBFS), dBTP\n");
    for (double f : { 1000.0, 3300.0, 7000.0, 11000.0, 15000.0 })
        std::printf("  %5.0f Hz  hard/clip1: HQ aus %5.2f  HQ an %5.2f   soft/clip1: HQ an %5.2f\n", f, truePeakDb (false, 1.0f, 1.0f, f), truePeakDb (true, 1.0f, 1.0f, f), truePeakDb (true, 1.0f, 0.0f, f));
    return 0;
}
