plugins {
    alias(libs.plugins.android.application)
}

android {
    namespace = "app.digitaldarkroom.bluengine"
    compileSdk {
        version = release(37)
    }

    defaultConfig {
        applicationId = "app.digitaldarkroom.bluengine"
        minSdk = 30
        targetSdk = 37
        versionCode = 1
        versionName = "1.0"

        testInstrumentationRunner = "androidx.test.runner.AndroidJUnitRunner"

        ndk {
            abiFilters += listOf("arm64-v8a")
        }

        externalNativeBuild {
            cmake {
                arguments(
                    "-DCMAKE_TOOLCHAIN_FILE=${file("../../cmake/toolchains/android-arm64-vulkan.cmake").absolutePath}",
                    "-DENGINE_BUILD_EXAMPLES=ON",
                    "-DENGINE_SHARED_MODULES=OFF"
                )

                targets("main")
            }
        }
    }

    externalNativeBuild {
        cmake {
            path = file("../../CMakeLists.txt")
            version = "4.3.0+"
        }
    }

    sourceSets {
        getByName("main") {
            assets.directories.add("../../resources")
        }
    }

    buildTypes {
        release {
            optimization {
                enable = true
                packageScope = setOf("androidx.**", "kotlin.**", "kotlinx.**")
            }
        }
    }
    compileOptions {
        sourceCompatibility = JavaVersion.VERSION_11
        targetCompatibility = JavaVersion.VERSION_11
    }
}

dependencies {
    implementation(libs.androidx.appcompat)
    implementation(libs.androidx.core.ktx)
    implementation(libs.material)
    testImplementation(libs.junit)
    androidTestImplementation(libs.androidx.espresso.core)
    androidTestImplementation(libs.androidx.junit)
}