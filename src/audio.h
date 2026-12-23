#pragma once

#include "wav.h"
#include <fftw3.h>
#include <stdint.h>

void pcm16_to_double(int16_t* in, double* out, size_t size);
void float_to_double(float* in, double* out, size_t size);
void avg_channels(double* input, size_t input_size, uint16_t num_channels, double* output);
void log_power_stft(double* input, size_t input_size, double* output);
