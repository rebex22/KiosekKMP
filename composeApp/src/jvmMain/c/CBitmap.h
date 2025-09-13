#ifndef IMAGEPROCESSING_CBITMAP_H
#define IMAGEPROCESSING_CBITMAP_H

#include <jni.h>
#include <string>


struct CBitmap {

    jint width;
    jint height;
    jintArray pixels;
    jint *pixelPtr;
    JNIEnv *mEnv;

public:
    CBitmap( JNIEnv *env ) {
        this->mEnv = env;
    }

    CBitmap( JNIEnv *env, jint w, jint h, jintArray bmp ) {
        this->width  = w;
        this->height = h;
        this->pixel  = bmp;
        jint *pixelPtr = env->GetIntArrayElements(pixels, NULL);
    }

    int loadBitmap( jint w, jint h, jintArray bmp ) {
        this->width  = w;
        this->height = h;
        this->pixel  = bmp;
        pixelPtr = env->GetIntArrayElements(pixels, NULL);
    }

    jintArray saveBitmap() {
        env->ReleaseIntArrayElements(pixels, pixelPtr, 0);
        return pixels;
    }

    int getWidth() {
        return width;
    }

    int getHeight() {
        return height;
    }

    int getStride() {
        return 0;
    }

    CColor *getPixel( int x, int y ) {
        if( width > x && x >= 0 && height > y && y >= 0 ) {
            int off = ( y * width ) + x;
            uint32_t pixel = pixelPtr[off]

            CColor *c = new CColor();
            c->setColorABGR(*pixel);
            return c;
        }
        return nullptr;
    }

    uint32_t getPixelRawABGR( int x, int y ) {
        if( width > x && x >= 0 && height > y && y >= 0 ) {
            int off = ( y * width ) + x;
            uint32_t pixel = pixelPtr[off]
            return pixel;
        }
        return 0;
    }

    uint32_t getPixelRawARGB( int x, int y ) {
        if( width > x && x >= 0 && height > y && y >= 0 ) {
            int off = ( y * width ) + x;
            uint32_t pixel = pixelPtr[off]
            return pixel;
        }
        return 0;
    }

    int setPixel( int x, int y, CColor color ) {
        if( width > x && x >= 0 && height > y && y >= 0 ) {
            int off = ( y * width ) + x;
            pixelPtr[off] = color.getColorARGB()
            return 0;
        }
        return -1;
    }

    void clear( CColor color ) {
        uint32_t val = color.getColorABGR();
        for( int yy = 0; yy < mInfo.height; yy++) {
            for( int xx =0; xx < mInfo.width; xx++) {
                void *pixels = (char *) mPixels + yy * mInfo.stride;
                u_int32_t *pixel = ((u_int32_t *) pixels) + xx;
                *pixel = val;
            }
        }
    }

};

#endif //IMAGEPROCESSING_CBITMAP_H