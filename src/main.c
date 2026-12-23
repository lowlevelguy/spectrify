#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "wav.h"
#include "render.h"
#include "audio.h"

void write_ppm(const char* filename, pixel_t* frame, size_t width, size_t height) {
    FILE* f = fopen(filename, "wb");
    fprintf(f, "P6\n%zu %zu\n255\n", width, height);
    fwrite(frame, sizeof(pixel_t), width * height, f);
    fclose(f);
}

int main() {
	printf("Spectrify - Generate Spectrogram from Audio File\n");

	FILE* input = fopen("tests/audio.wav", "rb");
	wav_info_t input_info = {0};

	if (input == NULL) {
		printf("Failed to open file");
		return -1;
	}

	// Testing wav.h
	if (wav_read_header(input, &input_info) != 0) {
		printf("Some error was encoutered.\n");
		return -1;
	}

	// Priting WAV file info
	printf("Audio format: %u\n", input_info.audio_format);
	printf("Number of channels: %u\n", input_info.num_channels);
	printf("Sample size: %u\n", input_info.block_align);
	printf("Bits per sample: %u\n", input_info.bits_per_sample);
	printf("Sample frequency: %u\n", input_info.sample_freq);
	printf("Byte rate: %u\n", input_info.byte_rate);
	printf("Data size: %u\n", input_info.data_size);
	printf("Data offset: %u\n", input_info.data_offset);

	// Reading audio frame by frame
	int read_samples = 0;
	int16_t buffer[4096];

	pixel_t frame[640 * 480];
	char out_ppm_path[sizeof("tests/out-000000.ppm")] = {0};

	for (size_t i = 0;; i++) {
		read_samples = wav_get_frame(input, input_info, 24, i, buffer, sizeof(buffer));
		if (read_samples == 0) {
			printf("Done reading.\n");
			break;
		}
		if (read_samples < 0) {
			printf("Some error occured. Return value: %d.\n", read_samples);
			break;
		}

		double pcm[read_samples];
		double levels[read_samples / 2 + 1];
		pcm16_to_double(buffer, pcm, read_samples);
		log_power_stft(pcm, read_samples, levels);

		render_frame(levels, sizeof(levels)/sizeof(double), frame, 640, 480);
		
		sprintf(out_ppm_path, "tests/out-%zu.ppm", i);
		write_ppm(out_ppm_path, frame, 640, 480);

		printf("Frame %zu processed (%s).\n", i, out_ppm_path);
	}


	return 0;
}
