#pragma once

#ifndef SIMULATION_H
#define SIMUALTION_H

#include "images.h"

typedef struct
{
	unsigned int seed;

	size_t width;
	size_t height;

	float background_brightness;
	float aurora_brightness;

	float noise_strength;
	float blur_Strength;
	float exposure;

	int number_of_arcs;
	int number_of_rays;
	int number_of_diffuse_regions;

} SimulationConfig;

typedef struct
{
	ImageRGBF scene;
	ImageRGB8 photograph;

	LabelMap labels;
	InstanceMap instances;

} SimualationResult;

void simualationDefault(SimulationConfig* _config);

int generateSimulation(const SimulationConfig* _config, SimualationResult* _result);

void resultSimulation(SimualationResult* _result);

#endif // !SIMULATION_H
