// Add a small int clamp helper.
static int ClampInt(int value, int fallback, int minValue, int maxValue)
{
    if (value < minValue) return fallback;
    if (value > maxValue) return maxValue;
    return value;
}

// Replace hard-resetting FPS to 120 with a clamp.
settings.iFPSCount = ClampInt(settings.iFPSCount, 120, 30, 120);

