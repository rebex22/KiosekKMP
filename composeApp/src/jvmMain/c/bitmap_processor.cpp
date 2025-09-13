#include <jni.h>
#include <cstdint> // Pre typy ako uint8_t
#include "cz_transoft_kiosek_NativeBitmapProcessor.h"

#define COLOR_BLACK 0xff000000
#define COLOR_WHITE 0xffffffff
#define COLOR_TRANSPARENT 0x00000000
#define VERSION 6

#define filterWidth     3
#define filterHeight    3

extern "C" JNIEXPORT jlong JNICALL
Java_cz_transoft_kiosek_NativeBitmapProcessor_floodfill( JNIEnv *env, jobject obj,
    jint width, jint height, jintArray pixels,
    jint x, jint y, jint color) {

    return 0;
}

extern "C" JNIEXPORT jlong JNICALL
Java_cz_transoft_kiosek_NativeBitmapProcessor_floodfillExt(JNIEnv *env, jobject obj,
    jint width1, jint height1, jintArray pixels1,
    jint width2, jint height2, jintArray pixels2,
    jint x, jint y, jint color, jboolean writeBooth ) {

    return 0;
}

extern "C" JNIEXPORT jlong JNICALL
Java_cz_transoft_kiosek_NativeBitmapProcessor_grayscale( JNIEnv *env, jobject obj,
    jint width, jint height, jintArray pixels ) {
    return 0;
}

extern "C" JNIEXPORT jlong JNICALL
Java_cz_transoft_kiosek_NativeBitmapProcessor_gamma( JNIEnv *env, jobject obj,
    jint width, jint height, jintArray pixels,
    jfloat gamma_value ) {
    return 0;
}

extern "C" JNIEXPORT jlong JNICALL
Java_cz_transoft_kiosek_NativeBitmapProcessor_brightness( JNIEnv *env, jobject obj,
    jint width, jint height, jintArray pixels,
    jfloat brightness_value ) {
    return 0;
}


extern "C" JNIEXPORT jlong JNICALL
Java_cz_transoft_kiosek_NativeBitmapProcessor_fillbitmap( JNIEnv *env, jobject obj,
    jint width, jint height, jintArray pixels ) {

    return 0;
}

extern "C" JNIEXPORT jint JNICALL
Java_cz_transoft_kiosek_NativeBitmapProcessor_getVersion( JNIEnv* env, jobject /* this */) {
    return VERSION;
}


// Názov funkcie vygenerovaný JNI
extern "C" JNIEXPORT jintArray JNICALL
Java_cz_transoft_kiosek_NativeBitmapProcessor_applyGrayscaleFilter(
    JNIEnv *env,
    jobject /* this */,
    jint width,
    jint height,
    jintArray pixels) {

    // 1. Získanie C++ pointera na dáta z jintArray
    // Tretí parameter (isCopy) je pointer na boolean, ktorý JNI nastaví na true,
    // ak bola vytvorená kópia poľa. My ho tu nepotrebujeme, tak dávame NULL.
    jint *pixelPtr = env->GetIntArrayElements(pixels, NULL);
    if (pixelPtr == nullptr) {
        // Nepodarilo sa alokovať pamäť
        return nullptr;
    }

    int numPixels = width * height;

    // 2. Spracovanie pixelov (príklad: prevod na odtiene šedej)
    for (int i = 0; i < numPixels; ++i) {
        // Získanie ARGB komponentov
        uint8_t alpha = (pixelPtr[i] >> 24) & 0xFF;
        uint8_t red =   (pixelPtr[i] >> 16) & 0xFF;
        uint8_t green = (pixelPtr[i] >>  8) & 0xFF;
        uint8_t blue =  (pixelPtr[i] >>  0) & 0xFF;

        // Priemerná hodnota pre odtieň šedej (jednoduchý algoritmus)
        uint8_t gray = (red * 0.299) + (green * 0.587) + (blue * 0.114);

        // Zloženie nového ARGB pixelu
        pixelPtr[i] = (alpha << 24) | (gray << 16) | (gray << 8) | gray;
    }

    // 3. Uvoľnenie poľa. Tretí parameter `0` znamená, že zmeny sa majú
    // skopírovať späť do pôvodného Java poľa (ak bola vytvorená kópia).
    // Ak by sme zmeny nechceli (napr. len čítanie), použili by sme JNI_ABORT.
    env->ReleaseIntArrayElements(pixels, pixelPtr, 0);

    // 4. Funkcia má vrátiť jintArray, takže vraciame pôvodný (teraz už upravený) parameter.
    return pixels;
}
