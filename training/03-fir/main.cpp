#include <kfr/base.hpp>
#include <kfr/dsp.hpp>
#include <kfr/io.hpp>

using namespace kfr;

#ifndef PYTHON_IS_INSTALLED
#define PYTHON_IS_INSTALLED 1
#endif

int main()
{
    println("KFR version: ", library_version());

    constexpr size_t taps_count = 127;
    univector<fbase, taps_count> low_taps;
    univector<fbase, taps_count> high_taps;
    expression_handle<fbase> window = to_handle(window_kaiser(taps_count));

    fir_lowpass(low_taps, 0.2, window, true);
    fir_highpass(high_taps, 0.2, window, true);

    univector<float> noise = truncate(gen_random_range(random_init(1, 2, 3, 4), -1.f, +1.f), 256);

    std::array<std::pair<univector<fbase, taps_count>, std::string>, 2> data;
    data.at(0) = { low_taps, "low" };
    data.at(1) = { high_taps, "high" };

    for (auto p: data)
    {
        // filter_fir<fbase, float> fir_filter(p.first);
        univector<float> filtered;
        // fir_filter.apply(filtered, noise);

        // using fir() instead of filter_fir
        auto expr = fir(noise, fir_params(p.first));
        filtered = truncate(expr, noise.size());

        println("noise_" + p.second + "[0..7]: ", noise.truncate(8));
        println("filtered_" + p.second + "[0..7]: ", filtered.truncate(8));

#if PYTHON_IS_INSTALLED
        plot_save("fir_input_noise_" + p.second, noise, "title='Input noise', div_by_N=True");
        plot_save("fir_output_noise_" + p.second, filtered, "title='Filtered noise', div_by_N=True");
#endif
    }

#if PYTHON_IS_INSTALLED
    println("SVG plots have been saved to svg directory");
#endif

    return 0;
}
