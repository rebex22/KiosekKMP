package cz.transoft.kiosek

import androidx.compose.ui.graphics.ImageBitmap
import java.io.Console

class ImageProcessorJvm : ImageProcessor {
    override fun processImageWithJni(originalBitmap: ImageBitmap): ImageBitmap? {
        var bmp: ImageBitmap? = null
        try {
            bmp = NativeBitmapProcessor.processImageWithJni(originalBitmap)
        }catch ( ex: Exception ) {
            println("ImageProcessor  error: ${ex.message}")
        }
        return bmp
    }

    override fun version(): Int {
        return NativeBitmapProcessor.versionJni()
    }
}