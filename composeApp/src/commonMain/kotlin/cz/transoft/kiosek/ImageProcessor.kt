package cz.transoft.kiosek

import androidx.compose.ui.graphics.ImageBitmap

interface ImageProcessor {
    fun processImageWithJni(originalBitmap: ImageBitmap): ImageBitmap?
    fun version(): Int
}