#ifndef IMAGEPROCESSING_CCOLOR_H
#define IMAGEPROCESSING_CCOLOR_H

#include <jni.h>
#include <string>

enum Colors {
    COLOR_WHITE      = 0xffffffff,
    COLOR_BLACK      = 0xff000000,
    COLOR_TRANSPARENT= 0x00000000,
    COLOR_RED        = 0xffd31e28,
    COLOR_GREEN      = 0xff4c9d2e,
    COLOR_BLUE       = 0xff2c66b6,
};


struct CColor {
    u_char red;
    u_char green;
    u_char blue;
    u_char alpha;

public:
    CColor() {
        red   = 0xff;
        green = 0xff;
        blue  = 0xff;
        alpha = 0xff;
    }

    CColor( uint32_t data ) {
        setColorARGB( data );
    }

    void setColorARGB( uint32_t data ) {
        alpha = (int)((data & 0xFF000000) >> 24);
        red   = (int)((data & 0x00FF0000) >> 16);
        green = (int)((data & 0x0000FF00) >> 8);
        blue  = (int) (data & 0x000000FF );
    }

    void setColorABGR( uint32_t data ) {
        alpha = (int)((data & 0xFF000000) >> 24);
        blue  = (int)((data & 0x00FF0000) >> 16);
        green = (int)((data & 0x0000FF00) >> 8);
        red   = (int) (data & 0x000000FF );
    }

    uint32_t getColorARGB() {
        uint32_t val =
                ((alpha << 24) & 0x00FF0000) |
                ((red   << 16) & 0x00FF0000) |
                ((green << 8)  & 0x0000FF00) |
                ( blue         & 0x000000FF);
        return val;
    }

    uint32_t getColorABGR() {
        uint32_t val =
                ((alpha << 24) & 0x00FF0000) |
                ((blue  << 16) & 0x00FF0000) |
                ((green << 8)  & 0x0000FF00) |
                ( red          & 0x000000FF);
        return val;
    }

    /*
        CColor c0( COLOR_TRANSPARENT );
        uint32_t c1 = c0;
     */
    operator uint32_t() { return getColorARGB(); }

};


#endif //IMAGEPROCESSING_CCOLOR_H
