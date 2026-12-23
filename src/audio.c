#include "audio.h"
#include <math.h>
#include <stdint.h>
#include <string.h>

void hann(double* w, size_t w_size) {
	for (size_t i = 0; i < w_size; i++)
		w[i] = 0.5 - 0.5 * cos(2 * M_PI * i / w_size);
}

void pcm16_to_double(int16_t* in, double* out, size_t size) {
	for (size_t i = 0; i < size; i++)
		out[i] = (double)in[i] / (INT16_MAX+1);
}

void float_to_double(float* in, double* out, size_t size) {
	for (size_t i = 0; i < size; i++)
		out[i] = in[i];
}

void avg_channels(double* input, size_t input_size, uint16_t num_channels, double* output) {
	for (size_t i = 0; i < input_size/num_channels; i++) {
		output[i] = 0;
		for (size_t j = 0; j < num_channels; j++)
			output[i] += input[num_channels * i + j];
		
		output[i] /= num_channels;
	}
}

void log_power_stft(fftw_plan plan, double* input, size_t input_size, fftw_complex* stft, double* output) {
	fftw_execute_dft_r2c(plan, input, stft);
	for (size_t i = 0; i < input_size/2+1; i++)
		output[i] = 10 * log10(stft[i][0]*stft[i][0] + stft[i][1]*stft[i][1]);
}
