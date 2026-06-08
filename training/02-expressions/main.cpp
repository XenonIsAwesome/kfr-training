#include <kfr/base.hpp>
#include <kfr/dsp.hpp>
#include <kfr/io.hpp>

using namespace kfr;

int main()
{
    println("KFR version: ", library_version());

    univector<fbase, 128> taps;

    // Window expression is lazy; freeze it so it owns its data and can be reused safely
    expression_handle<fbase> win = to_handle(window_kaiser(taps.size()));
    // auto win = window_kaiser(taps.size());  // doesn't compile
    // univector<float> win = truncate(window_kaiser(taps.size()), taps.size());  // doesn't compile

    // Design a lowpass FIR: window shapes the taps to control ripple and transition width
    fir_lowpass(taps, 0.1, win, true);

    println("First 16 taps: ", taps.truncate(16));

    return 0;
}
