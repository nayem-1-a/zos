package org.zos.mobile

import android.app.Activity
import android.content.Context
import android.net.ConnectivityManager
import android.net.NetworkCapabilities
import android.os.Build
import android.os.Bundle
import android.view.Gravity
import android.view.View
import android.widget.Button
import android.widget.LinearLayout
import android.widget.ScrollView
import android.widget.TextView

class MainActivity : Activity() {
    private external fun nativeCoreStatus(): String

    companion object {
        init {
            System.loadLibrary("zos_mobile")
        }
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        val content = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setPadding(28, 32, 28, 24)
        }

        val title = TextView(this).apply {
            text = "ZOS Mobile"
            textSize = 30f
            contentDescription = "ZOS Mobile feasibility prototype"
        }
        content.addView(title)

        val subtitle = TextView(this).apply {
            text = "ARM64 reference-device feasibility prototype"
            textSize = 15f
            setPadding(0, 4, 0, 20)
        }
        content.addView(subtitle)

        val details = TextView(this).apply {
            textSize = 15f
            setTextIsSelectable(true)
            text = buildDeviceReport()
        }
        content.addView(details)

        val refresh = Button(this).apply {
            text = "Refresh device report"
            setOnClickListener { details.text = buildDeviceReport() }
        }
        content.addView(refresh)

        val scroll = ScrollView(this).apply { addView(content) }
        setContentView(scroll)
    }

    private fun buildDeviceReport(): String {
        val connectivity = getSystemService(Context.CONNECTIVITY_SERVICE) as ConnectivityManager
        val network = connectivity.activeNetwork
        val capabilities = network?.let { connectivity.getNetworkCapabilities(it) }
        val networkStatus = when {
            capabilities == null -> "No active network"
            capabilities.hasTransport(NetworkCapabilities.TRANSPORT_WIFI) -> "Wi-Fi"
            capabilities.hasTransport(NetworkCapabilities.TRANSPORT_CELLULAR) -> "Cellular"
            capabilities.hasTransport(NetworkCapabilities.TRANSPORT_ETHERNET) -> "Ethernet"
            else -> "Connected (other transport)"
        }
        val touch = packageManager.hasSystemFeature("android.hardware.touchscreen")
        return buildString {
            appendLine("Device: ${Build.MANUFACTURER} ${Build.MODEL}")
            appendLine("Android: ${Build.VERSION.RELEASE} (API ${Build.VERSION.SDK_INT})")
            appendLine("Supported ABIs: ${Build.SUPPORTED_ABIS.joinToString()}")
            appendLine("Touchscreen: ${if (touch) "available" else "not detected"}")
            appendLine("Network: $networkStatus")
            appendLine()
            appendLine("Shared native core:")
            appendLine(nativeCoreStatus())
            appendLine()
            appendLine("Status: feasibility prototype only.")
            appendLine("This app is not a replacement phone OS and does not alter Android boot, kernel, or partitions.")
        }
    }
}
