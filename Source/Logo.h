/**
 * @file Logo.h
 * @brief Software SVG rasterizer for the embedded TIT logo asset.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @brief Rasterizes the embedded TIT SVG logo into a software ARGB image.
 *
 * Uses the SVG drawable's intrinsic bounds when @p width or @p height is
 * non-positive, allowing callers to request either native vector size or
 * quantized high-DPI raster buckets.
 *
 * @param width   Target raster width in pixels, or 0 for intrinsic SVG width.
 * @param height  Target raster height in pixels, or 0 for intrinsic SVG height.
 * @return Software ARGB image containing the centred logo.
 */
juce::Image getLogo (int width = 0, int height = 0);