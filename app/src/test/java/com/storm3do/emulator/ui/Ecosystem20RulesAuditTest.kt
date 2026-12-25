package com.storm3do.emulator.ui

import com.storm3do.emulator.model.ThreeDoCoreConfig
import org.junit.Assert.assertEquals
import org.junit.Assert.assertFalse
import org.junit.Assert.assertTrue
import org.junit.Test
import java.io.File

class Ecosystem20RulesAuditTest {

    private fun resolveRepoRoot(): File {
        var cur: File? = File(".").canonicalFile
        while (cur != null) {
            if (File(cur, "app/build.gradle.kts").isFile && File(cur, "core/CMakeLists.txt").isFile) {
                return cur
            }
            cur = cur.parentFile
        }
        error("Could not locate STORM 3DO repository root from ${File(".").canonicalPath}")
    }

    @Test
    fun nativeVulkanLandscapePreRotationAndShaderEngineFixesArePresent() {
        val root = resolveRepoRoot()
        val vkCpp = File(root, "core/jni/storm_vulkan_renderer.cpp").readText(Charsets.UTF_8)
        assertTrue(vkCpp.contains("caps.currentTransform"))
        assertTrue(vkCpp.contains("VK_SURFACE_TRANSFORM_ROTATE_90_BIT_KHR"))
        assertTrue(vkCpp.contains("VK_API_VERSION_1_0"))

        val spvH = File(root, "core/jni/storm_vk_present_spv.h").readText(Charsets.UTF_8)
        assertTrue(spvH.contains("kStormVkPresentVertSpv"))

        val libraCpp = File(root, "core/jni/storm_librashader.cpp").readText(Charsets.UTF_8)
        assertTrue(libraCpp.contains("GL_TEXTURE_MAX_LEVEL"))
        assertTrue(libraCpp.contains("GL_TEXTURE_BASE_LEVEL"))
        assertTrue(libraCpp.contains("force_no_mipmaps = true"))

        val shadersJs = File(root, "windows/ui/shaders.js").readText(Charsets.UTF_8)
        assertTrue(shadersJs.contains("VERT_SRC"))
        assertTrue(shadersJs.contains("FRAG_PROGRAMS"))
        assertTrue(shadersJs.contains("sharp_bilinear"))
        assertTrue(File(root, "windows/assets/shaders/shaders_catalog.json").isFile)
    }

    @Test
    fun all6PlatformBezelsAnd14DropdownIconsDeployedAndClean() {
        val root = resolveRepoRoot()
        val platforms = listOf("3do", "panasonic_m2", "konami_m2", "atari_3do_proto")
        val styles = listOf(
            "classic_3d",
            "fz1_graphite_3d",
            "fz10_matte_3d",
            "goldstar_cobalt_3d",
            "sanyo_pearl_3d",
        )
        for (plat in platforms) {
            for (style in styles) {
                for (suffix in listOf(".webp")) {
                    assertTrue(
                        "Missing Android bezel $plat/$style$suffix",
                        File(root, "app/src/main/assets/bezels/$plat/$style$suffix").isFile,
                    )
                    assertTrue(
                        "Missing Windows bezel $plat/$style$suffix",
                        File(root, "windows/assets/bezels/$plat/$style$suffix").isFile,
                    )
                }
            }
        }
        val manifest = File(root, "app/src/main/assets/bezels/bezel_manifest.json").readText(Charsets.UTF_8)
        assertFalse(manifest.contains("RetroArch", ignoreCase = true))
        assertFalse(manifest.contains("Bezel Project", ignoreCase = true))

        val icons = listOf(
            "ic_plat_all.png", "ic_plat_3do.png", "ic_plat_3do_fz10.png",
            "ic_plat_3do_goldstar.png", "ic_plat_panasonic_m2.png", "ic_plat_konami_m2.png", "ic_plat_atari_3do_proto.png",
            "ic_cat_all_games.png", "ic_cat_favorites.png", "ic_cat_recent.png",
            "ic_cat_unplayed.png", "ic_cat_saves.png", "ic_cat_translations.png", "ic_cat_achievements.png",
        )
        for (ic in icons) {
            assertTrue("Missing Android icon $ic", File(root, "app/src/main/res/drawable-nodpi/$ic").isFile)
            }
        assertTrue("Missing Windows icon.png", File(root, "windows/assets/icon.png").isFile)
        assertTrue("Missing Windows tv_card_indian_head.png", File(root, "windows/assets/tv_card_indian_head.png").isFile)
        val winAppJs = File(root, "windows/ui/app.js").readText(Charsets.UTF_8)
        assertTrue("Missing Windows SVG ICON map", winAppJs.contains("const ICON ="))
        val winBezelCatalog = File(root, "windows/assets/bezels/bezels_catalog.json").readText(Charsets.UTF_8)
        assertFalse(winBezelCatalog.contains("RetroArch", ignoreCase = true))
        assertFalse(winBezelCatalog.contains("Bezel Project", ignoreCase = true))
    }

    @Test
    fun ecosystemDefaultsP2RewindSpeedSgwDirectPlayAndBackBarContractsHold() {
        val cfg = ThreeDoCoreConfig()
        assertFalse("FPS counter must default OFF", cfg.showFpsCounter)
        assertFalse("Platform badges on covers must default OFF", cfg.showPlatformBadge)
        assertFalse("SGW Direct Play must default OFF (opt-in)", cfg.sgwDirectPlayEnabled)
        assertEquals("stable", cfg.updateChannel)
        assertEquals(1.0f, cfg.rewindSpeedMultiplier, 0.01f)

        val root = resolveRepoRoot()
        val coreH = File(root, "core/include/storm_3do_core.h").readText(Charsets.UTF_8)
        assertTrue(coreH.contains("storm_3do_set_player_keys"))
        assertTrue(coreH.contains("storm_3do_rewind_step_speed"))

        val nativeKt = File(root, "app/src/main/java/ru/stormgames/threedo/NativeCore.kt").readText(Charsets.UTF_8)
        assertTrue(nativeKt.contains("nativeSetPlayerKeys"))
        assertTrue(nativeKt.contains("nativeRewindStepSpeed"))

        val emuKt = File(root, "app/src/main/java/com/storm3do/emulator/ui/emulator/EmulatorActivity.kt").readText(Charsets.UTF_8)
        assertTrue(emuKt.contains("OnBackPressedCallback"))
        assertTrue(emuKt.contains("Alignment.TopCenter"))

        val ruXml = File(root, "app/src/main/res/values-b+ru/strings.xml").readText(Charsets.UTF_8)
        assertTrue("Russian locale must use Бейджи RetroAchievements", ruXml.contains("Бейджи RetroAchievements"))
        val deXml = File(root, "app/src/main/res/values-de/strings.xml").readText(Charsets.UTF_8)
        assertFalse("German XML must not leak raw 'Rewind-'", deXml.contains("Rewind-Puffer"))
        val idXml = File(root, "app/src/main/res/values-b+id/strings.xml").readText(Charsets.UTF_8)
        assertFalse("Indonesian XML must not leak raw 'Rewind'", Regex("""name="sys_rewind">Rewind<""").containsMatchIn(idXml))
    }
}
