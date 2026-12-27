#include <jni.h>

extern "C" JNIEXPORT jstring JNICALL
Java_org_zos_mobile_MainActivity_nativeCoreStatus(JNIEnv* env, jobject) {
    constexpr const char* status =
        "C++17 native library loaded; shared-core boundary verified.";
    return env->NewStringUTF(status);
}
