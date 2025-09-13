package cz.transoft.kiosek

interface Platform {
    val name: String
}

expect fun getPlatform(): Platform

expect fun getImageProcessor() : ImageProcessor?