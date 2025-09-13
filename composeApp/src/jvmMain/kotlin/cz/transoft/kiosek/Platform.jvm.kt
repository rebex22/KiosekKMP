package cz.transoft.kiosek

import androidx.compose.ui.graphics.ImageBitmap

class JVMPlatform: Platform {
    override val name: String = "Java ${System.getProperty("java.version")}"
}

actual fun getPlatform(): Platform = JVMPlatform()

actual fun getImageProcessor() : ImageProcessor? {
    val proc = ImageProcessorJvm()
    return proc
}