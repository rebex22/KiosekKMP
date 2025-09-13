package cz.transoft.kiosek

class WasmPlatform: Platform {
    override val name: String = "Web with Kotlin/Wasm"
}

actual fun getPlatform(): Platform = WasmPlatform()

actual fun getImageProcessor() : ImageProcessor? {
    return null
}