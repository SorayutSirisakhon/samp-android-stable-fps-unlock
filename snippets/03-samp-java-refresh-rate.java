// Add imports.
import android.os.Build;
import android.view.Display;

// Add inside your Activity class.
private float getDisplayRefreshRate() {
    Display display;
    if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
        display = getDisplay();
    } else {
        display = getWindowManager().getDefaultDisplay();
    }

    if (display == null) {
        return 60.0f;
    }

    float refreshRate = display.getRefreshRate();
    if (Float.isNaN(refreshRate) || refreshRate < 30.0f) {
        return 60.0f;
    }
    return refreshRate;
}

// Call before native game initialization.
float refreshRate = getDisplayRefreshRate();
setDisplayRefreshRate(refreshRate);

// Add native declaration.
private native void setDisplayRefreshRate(float refreshRate);

