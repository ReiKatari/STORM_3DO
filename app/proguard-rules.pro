-keepattributes SourceFile,LineNumberTable
-keepattributes *Annotation*,Signature,InnerClasses,EnclosingMethod
-keepclassmembers enum * { *; }

# Keep JNI bridge and native DTOs intact
-keep class ru.stormgames.threedo.NativeCore { *; }
-keep class ru.stormgames.threedo.RomInfo { *; }
-keep class ru.stormgames.threedo.** { *; }

# Keep app models, preferences, RetroAchievements, and Dual-Mirror Updater DTOs
-keep class com.storm3do.emulator.model.** { *; }
-keep class com.storm3do.emulator.data.** { *; }
-keep class com.storm3do.emulator.update.** { *; }
-keep class com.storm3do.emulator.vulkandriver.** { *; }
-keep class com.storm3do.emulator.sgw.** { *; }

# Keep Parcelables & standard JSON/Coil integrations
-keepclassmembers class * implements android.os.Parcelable {
    public static final ** CREATOR;
}
-keep class org.json.** { *; }
-keep class coil.** { *; }
-keep class * implements coil.fetch.Fetcher { *; }
-keep class * implements coil.fetch.Fetcher$Factory { *; }
