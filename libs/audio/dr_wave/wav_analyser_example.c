/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wav_analyser_example.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 14:35:00 by raphalme         #+#    #+#             */
/*   Updated: 2025/08/07 14:35:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/**
 * @file wav_analyser_example.c
 * @brief Example usage of dr_wav_analyser library for cub3D project
 * 
 * This file demonstrates how to use the WAV analyser to:
 * - Check individual audio files
 * - Validate entire sound collections
 * - Optimize audio assets for gaming performance
 */

#include "dr_wav_analyser.h"
#include <stdio.h>

/**
 * @brief Analyze a single WAV file and display results
 */
void	example_single_file_analysis(void)
{
	t_wav_analysis	*analysis;

	printf("=== Single File Analysis Example ===\n");
	
	// Analyze a footstep sound file
	analysis = drwav_analyze_file("assets/sounds/footstep.wav");
	if (analysis)
	{
		// Print detailed analysis
		drwav_print_analysis(analysis);
		
		// Check if it's game-ready
		if (drwav_is_game_ready(analysis))
			printf("✅ This sound is optimized for cub3D!\n");
		else
			printf("⚠️ Consider optimizing this sound for better performance\n");
		
		drwav_free_analysis(analysis);
	}
}

/**
 * @brief Analyze all audio assets in the project
 */
void	example_collection_analysis(void)
{
	char	*sound_files[] = {
		"assets/sounds/footstep.wav",
		"assets/sounds/door_open.wav",
		"assets/sounds/door_close.wav",
		"assets/sounds/ambient.wav",
		"assets/sounds/victory.wav",
		"assets/sounds/defeat.wav"
	};
	int		file_count = 6;

	printf("=== Audio Collection Analysis ===\n");
	
	// Analyze all sound files at once
	drwav_analyze_collection(sound_files, file_count);
}

/**
 * @brief Check audio compatibility for OpenAL
 */
void	example_openal_compatibility_check(void)
{
	t_wav_analysis	*analysis;
	char			*test_file = "assets/sounds/test_sound.wav";

	printf("=== OpenAL Compatibility Check ===\n");
	
	analysis = drwav_analyze_file(test_file);
	if (analysis)
	{
		printf("Checking OpenAL compatibility for: %s\n", test_file);
		
		// Check format compatibility
		if (analysis->format_tag == DR_WAVE_FORMAT_PCM)
			printf("✅ PCM format - Fully compatible with OpenAL\n");
		else
			printf("⚠️ Non-PCM format - May need conversion\n");
		
		// Check channel compatibility
		if (analysis->channels <= 2)
			printf("✅ Mono/Stereo - Compatible with OpenAL\n");
		else
			printf("❌ Multi-channel - OpenAL may not support\n");
		
		// Check sample rate
		if (analysis->sample_rate == 44100 || analysis->sample_rate == 48000)
			printf("✅ Standard sample rate - Optimal performance\n");
		else if (analysis->sample_rate > 48000)
			printf("⚠️ High sample rate - May impact performance\n");
		else
			printf("⚠️ Low sample rate - Quality may be reduced\n");
		
		drwav_free_analysis(analysis);
	}
}

/**
 * @brief Performance optimization checker for cub3D
 */
void	example_performance_optimization(void)
{
	t_wav_analysis	*analysis;
	char			*files[] = {
		"assets/sounds/ambient_music.wav",
		"assets/sounds/short_sfx.wav"
	};
	int				i;

	printf("=== Performance Optimization Analysis ===\n");
	
	for (i = 0; i < 2; i++)
	{
		analysis = drwav_analyze_file(files[i]);
		if (analysis)
		{
			printf("\n📁 File: %s\n", files[i]);
			
			// Memory usage estimation
			double memory_mb = (double)(analysis->total_frames * 
				analysis->channels * sizeof(short)) / (1024.0 * 1024.0);
			printf("💾 Memory usage: %.2f MB when loaded\n", memory_mb);
			
			// Loading time estimation (rough)
			double load_time_ms = analysis->file_size_mb * 10.0; // ~10ms per MB
			printf("⏱️ Estimated load time: %.1f ms\n", load_time_ms);
			
			// Recommendations
			if (analysis->duration_seconds > 30.0)
				printf("💡 Long audio - Consider streaming instead of loading\n");
			if (memory_mb > 10.0)
				printf("💡 High memory usage - Consider compression\n");
			if (analysis->sample_rate > 44100)
				printf("💡 High sample rate - 44.1kHz sufficient for games\n");
			
			drwav_free_analysis(analysis);
		}
	}
}

/**
 * @brief Batch validation for audio pipeline
 */
void	example_batch_validation(void)
{
	t_wav_analysis	*analysis;
	char			*asset_dirs[] = {
		"assets/sounds/",
		"assets/music/",
		"assets/ambient/"
	};
	char			full_path[256];
	int				valid_files = 0;
	int				total_files = 0;

	printf("=== Batch Audio Validation ===\n");
	
	// This is a simplified example - in practice you'd scan directories
	char *test_files[] = {
		"footstep1.wav", "footstep2.wav", "door.wav", 
		"bgm.wav", "wind.wav", "water.wav"
	};
	
	for (int i = 0; i < 6; i++)
	{
		snprintf(full_path, sizeof(full_path), "assets/sounds/%s", test_files[i]);
		analysis = drwav_analyze_file(full_path);
		
		total_files++;
		if (analysis)
		{
			if (drwav_is_game_ready(analysis))
				valid_files++;
			else
				printf("❌ %s needs optimization\n", test_files[i]);
			
			drwav_free_analysis(analysis);
		}
		else
		{
			printf("❌ Cannot analyze %s\n", test_files[i]);
		}
	}
	
	printf("\n📊 Validation Summary:\n");
	printf("   Valid files: %d/%d (%.1f%%)\n", 
		valid_files, total_files, (float)valid_files/total_files * 100.0);
	
	if (valid_files == total_files)
		printf("🎉 All audio assets are game-ready!\n");
	else
		printf("⚠️ Some files need optimization for optimal performance\n");
}

/**
 * @brief Main function demonstrating all examples
 */
int	main(void)
{
	printf("🎵 dr_wav_analyser Examples for cub3D 🎮\n");
	printf("=========================================\n\n");
	
	// Run all examples
	example_single_file_analysis();
	printf("\n");
	
	example_collection_analysis();
	printf("\n");
	
	example_openal_compatibility_check();
	printf("\n");
	
	example_performance_optimization();
	printf("\n");
	
	example_batch_validation();
	
	printf("\n🏁 Analysis complete! Use these insights to optimize your audio assets.\n");
	return (0);
}
