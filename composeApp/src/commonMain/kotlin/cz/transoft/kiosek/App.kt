package cz.transoft.kiosek

import androidx.compose.animation.AnimatedVisibility
import androidx.compose.foundation.Canvas
import androidx.compose.foundation.Image
import androidx.compose.foundation.background
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.safeContentPadding
import androidx.compose.material3.Button
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Text
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.graphics.ImageBitmap
import androidx.compose.ui.graphics.asSkiaBitmap
import org.jetbrains.compose.resources.painterResource
import org.jetbrains.compose.ui.tooling.preview.Preview

import kiosek.composeapp.generated.resources.Res
import kiosek.composeapp.generated.resources.bottom_right_2_top_0
import kiosek.composeapp.generated.resources.bottom_right_2_top_4
import kiosek.composeapp.generated.resources.compose_multiplatform
import org.jetbrains.compose.resources.imageResource

@Composable
@Preview
fun App() {
    MaterialTheme {
        var showContent by remember { mutableStateOf(false) }
        Column(
            modifier = Modifier
                .background(MaterialTheme.colorScheme.primaryContainer)
                .safeContentPadding()
                .fillMaxSize(),
            horizontalAlignment = Alignment.CenterHorizontally,
        ) {
            /*
            Button(onClick = { showContent = !showContent }) {
                Text("Click me!")
            }
            AnimatedVisibility(showContent) {
                val greeting = remember { Greeting().greet() }
                Column(
                    modifier = Modifier.fillMaxWidth(),
                    horizontalAlignment = Alignment.CenterHorizontally,
                ) {
                    Image(painterResource(Res.drawable.compose_multiplatform), null)
                    Text("Compose: $greeting")
                }
            }*/
            DrawBitmapOnCanvasExample()
        }
    }
}

@Composable
fun DrawBitmapOnCanvasExample() {
    val imageBitmap0 = imageResource(Res.drawable.bottom_right_2_top_0)
    val imageBitmap1 = imageResource(Res.drawable.bottom_right_2_top_4)
    var bmp by remember { mutableStateOf<ImageBitmap?>(null) }

    LaunchedEffect( Unit ) {
        val imgProc = getImageProcessor()
        imgProc?.let {
            val ver = it.version()
            println("Native ImgLibrary: $ver")
            bmp = it.processImageWithJni( imageBitmap1 )
        }
    }

    Canvas(modifier = Modifier.fillMaxSize()) {
        drawImage(
            image = imageBitmap0,
            // Voliteľný parameter: pozícia ľavého horného rohu
            // Ak ho nezadáte, vykreslí sa na pozíciu (0, 0)
            topLeft = Offset(x = 100f, y = 10f)
        )
        drawImage(
            image = imageBitmap1,
            // Voliteľný parameter: pozícia ľavého horného rohu
            // Ak ho nezadáte, vykreslí sa na pozíciu (0, 0)
            topLeft = Offset(x = 100f, y = 150f)
        )
        bmp?.let {
            drawImage(
                image = it,
                // Voliteľný parameter: pozícia ľavého horného rohu
                // Ak ho nezadáte, vykreslí sa na pozíciu (0, 0)
                topLeft = Offset(x = 100f, y = 250f)
            )
        }
    }
}