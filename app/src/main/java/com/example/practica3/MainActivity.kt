package com.example.practica3

import android.os.Bundle
import android.util.Log
import androidx.appcompat.app.AppCompatActivity
import com.example.practica3.databinding.ActivityMainBinding
import org.opencv.android.OpenCVLoader
import org.opencv.android.Utils
import org.opencv.core.Mat

class MainActivity : AppCompatActivity() {

    private lateinit var binding: ActivityMainBinding
    private var motorListo = false

    external fun clasificarDibujo(addrInput: Long): String

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        binding = ActivityMainBinding.inflate(layoutInflater)
        setContentView(binding.root)

        try {
            if (!OpenCVLoader.initDebug()) Log.e("OpenCV", "Error init")
            System.loadLibrary("opencv_java4")
            System.loadLibrary("practica3")
            motorListo = true
            binding.txtResultado.text = "SISTEMA LISTO"
        } catch (e: UnsatisfiedLinkError) {
            binding.txtResultado.text = "ERROR DE LIBRERÍAS"
        }

        binding.btnClasificar.setOnClickListener {
            if (!motorListo) return@setOnClickListener

            val bitmap = binding.drawingView.getBitmap()
            if (bitmap != null) {
                val mat = Mat()
                Utils.bitmapToMat(bitmap, mat)
                try {
                    val r = clasificarDibujo(mat.nativeObjAddr)
                    binding.txtResultado.text = r // Mostrará: "Figura (XX.X%)"
                } catch (t: Throwable) {
                    binding.txtResultado.text = "Error en JNI"
                } finally {
                    mat.release()
                }
            }
        }

        binding.btnLimpiar.setOnClickListener {
            binding.drawingView.clear()
            binding.txtResultado.text = "Dibuja una forma..."
        }
    }
}