// Add near the native function declarations.
void SetDisplayRefreshRate(float refreshRate);

// Add as a native method implementation.
void JNICALL NativeSampSetDisplayRefreshRate(JNIEnv* env, jobject thiz, jfloat refreshRate)
{
    SetDisplayRefreshRate(static_cast<float>(refreshRate));
}

// Add this line to your SAMP JNINativeMethod array.
{"setDisplayRefreshRate", "(F)V", reinterpret_cast<void*>(NativeSampSetDisplayRefreshRate)},

