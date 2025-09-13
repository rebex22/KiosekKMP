package cz.transoft.kiosek

import androidx.compose.ui.graphics.ImageBitmap
import androidx.compose.ui.graphics.toComposeImageBitmap
import java.awt.image.BufferedImage
import java.nio.file.Files
import java.nio.file.StandardCopyOption

object NativeBitmapProcessor {
    external fun applyGrayscaleFilter(width: Int, height: Int, pixels: IntArray): IntArray

    external fun getVersion(): Int
    external fun floodfill(width: Int, height: Int, pixels: IntArray, x: Int, y: Int, color: Int): Long
    external fun floodfillExt(
        width1: Int, height1: Int, pixels1: IntArray,
        width2: Int, height2: Int, pixels2: IntArray,
        x: Int,
        y: Int,
        color: Int,
        writeBooth: Boolean
    ): Long

    external fun brightness(width: Int, height: Int, pixels: IntArray, brightness_value: Float): Long
    external fun gamma(width: Int, height: Int, pixels: IntArray, gamma_value: Float): Long
    external fun grayscale(width: Int, height: Int, pixels: IntArray): Long
    external fun fillbitmap(width: Int, height: Int, pixels: IntArray): Long

    // 2. Načítanie natívnej knižnice
    // Názov knižnice musí zodpovedať tomu, čo vygeneruje váš build systém (napr. CMake).
    init {
        // Na Windows to bude `bitmap_processor.dll`, na Linux `libbitmap_processor.so`, na macOS `libbitmap_processor.dylib`
        // System.loadLibrary("bitmap_processor")
        loadLibraryFromJar()
    }

    private fun loadLibraryFromJar() {
        val osName = System.getProperty("os.name").lowercase()
        val osArch = System.getProperty("os.arch").lowercase()

        val (pathPrefix, libExtension) = when {
            "windows" in osName -> "windows-x86_64" to ".dll"
            "linux" in osName -> "linux-x86_64" to ".so"
            "mac" in osName || "darwin" in osName -> "macos-x86_64" to ".dylib"
            else -> throw UnsatisfiedLinkError("Nepodporovaný operační systém: $osName")
        }

        val libFileName = (if (libExtension == ".so") "libbitmap_processor" else "bitmap_processor") + libExtension
        val resourcePath = "/libs/$pathPrefix/$libFileName"

        // Získání streamu k naší knihovně uvnitř JARu
        val resourceStream = NativeBitmapProcessor::class.java.getResourceAsStream(resourcePath)
            ?: throw UnsatisfiedLinkError("Nativní knihovna nebyla nalezena v JARu na cestě: $resourcePath")

        // Vytvoření dočasného souboru
        val tempFile = Files.createTempFile("bitmap_processor", libExtension)

        // Nastavení, aby se soubor smazal po ukončení JVM
        tempFile.toFile().deleteOnExit()

        // Zkopírování knihovny z JARu do dočasného souboru
        resourceStream.use { input ->
            Files.copy(input, tempFile, StandardCopyOption.REPLACE_EXISTING)
        }

        // Načtení knihovny z její absolutní cesty na disku
        System.load(tempFile.toAbsolutePath().toString())
    }

    fun versionJni() : Int {
        try {
            return NativeBitmapProcessor.getVersion()
        }catch ( ex: Exception ) {
            println("Error: ${ex.message}")
        }
        return -1;
    }

    // Funkcia, ktorá zoberie ImageBitmap, spracuje ju a vráti novú ImageBitmap
    fun processImageWithJni( originalBitmap: ImageBitmap ): ImageBitmap {
        val width  = originalBitmap.width
        val height = originalBitmap.height

        // 3. Extrahovanie pixelov do IntArray
        // Každý Int reprezentuje jeden pixel vo formáte ARGB.
        val pixelBuffer = IntArray(width * height)
        originalBitmap.readPixels(
            buffer = pixelBuffer,
            startX = 0,
            startY = 0,
            width  = width,
            height = height
        )

        // 4. Volanie natívnej funkcie
        val processedPixels = NativeBitmapProcessor.applyGrayscaleFilter(width, height, pixelBuffer)

        val bufferedImage = BufferedImage(width, height, BufferedImage.TYPE_INT_ARGB)
        bufferedImage.setRGB(0, 0, width, height, processedPixels, 0, width)
        return bufferedImage.toComposeImageBitmap()
    }
}