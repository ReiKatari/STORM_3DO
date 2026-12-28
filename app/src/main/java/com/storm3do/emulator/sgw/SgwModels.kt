package com.storm3do.emulator.sgw

import android.net.Uri
import com.storm3do.emulator.model.ConsoleSystem
import com.storm3do.emulator.model.RomEntry
import kotlinx.serialization.Serializable
import ru.stormgames.threedo.NativeCore

enum class SgwPlatform(
    val platformId: Int,
    val label: String,
    val linkedGroup: String,
    val queryApi: Boolean = true,
) {
    THREEDO_FZ1(105, "Panasonic 3DO Interactive Multiplayer", "3do_family"),
    THREEDO_FZ10(0, "Panasonic 3DO (FZ-10)", "3do_family", queryApi = false),
    THREEDO_GOLDSTAR(0, "Panasonic 3DO (GoldStar)", "3do_family", queryApi = false),
    PANASONIC_M2(215, "Panasonic M2", "3do_family"),
    KONAMI_M2(513, "Konami M2", "3do_family"),
    ATARI_3DO_PROTO(406, "Atari 3DO Prototype", "3do_family");

    fun toConsoleSystem(): ConsoleSystem = when (this) {
        THREEDO_FZ1 -> ConsoleSystem.THREEDO_FZ1
        THREEDO_FZ10 -> ConsoleSystem.THREEDO_FZ10
        THREEDO_GOLDSTAR -> ConsoleSystem.THREEDO_GOLDSTAR
        PANASONIC_M2 -> ConsoleSystem.PANASONIC_M2
        KONAMI_M2 -> ConsoleSystem.KONAMI_M2
        ATARI_3DO_PROTO -> ConsoleSystem.ATARI_3DO_PROTO
    }

    fun matchesFilter(entry: SgwGameEntry): Boolean =
        entry.platform == this || entry.platform.linkedGroup == linkedGroup

    fun matchesPlatform(other: SgwPlatform): Boolean =
        other == this || other.linkedGroup == linkedGroup

    companion object {
        fun matchesFilter(filterPlatform: SgwPlatform?, entry: SgwGameEntry): Boolean =
            filterPlatform == null || filterPlatform.matchesFilter(entry)

        fun fromPlatformId(id: Int): SgwPlatform? =
            if (id <= 0) null else entries.firstOrNull { it.platformId == id }

        fun fromConsoleSystem(system: ConsoleSystem): SgwPlatform = when (system) {
            ConsoleSystem.THREEDO_FZ1 -> THREEDO_FZ1
            ConsoleSystem.THREEDO_FZ10 -> THREEDO_FZ10
            ConsoleSystem.THREEDO_GOLDSTAR -> THREEDO_GOLDSTAR
            ConsoleSystem.PANASONIC_M2 -> PANASONIC_M2
            ConsoleSystem.KONAMI_M2 -> KONAMI_M2
            ConsoleSystem.ATARI_3DO_PROTO -> ATARI_3DO_PROTO
        }

        fun fromNativePlatform(platform: Int): SgwPlatform = when (platform) {
            NativeCore.PLATFORM_THREEDO_FZ10 -> THREEDO_FZ10
            NativeCore.PLATFORM_THREEDO_GOLDSTAR -> THREEDO_GOLDSTAR
            NativeCore.PLATFORM_PANASONIC_M2 -> PANASONIC_M2
            NativeCore.PLATFORM_KONAMI_M2 -> KONAMI_M2
            NativeCore.PLATFORM_ATARI_3DO_PROTO -> ATARI_3DO_PROTO
            else -> THREEDO_FZ1
        }
    }
}

enum class SgwSourceKind {
    MAIN_CATALOG,
    TRANSLATION,
}

enum class SgwEntryStatus {
    NOT_INSTALLED,
    INSTALLED,
    UPDATE_AVAILABLE,
}

data class SgwTranslationRelease(
    val id: Int,
    val gameId: Int,
    val version: String,
    val translatorTeam: String,
    val notes: String,
    val fileUrl: String,
    val fileSizeBytes: Long,
    val updatedAt: String,
    val translationType: String? = null,
    val progress: Int? = null,
    val fileName: String? = null,
    val chdSha1: String? = null,
    val md5: String? = null,
    val crc: String? = null,
)

data class SgwGameEntry(
    val id: Int,
    val title: String,
    val normalizedTitle: String,
    val platform: SgwPlatform,
    val version: String,
    val releaseYear: Int?,
    val fileSizeBytes: Long,
    val coverUrl: String?,
    val downloadUrl: String,
    val fallbackDownloadUrl: String?,
    val sourceKind: SgwSourceKind,
    val hasTranslation: Boolean = false,
    val translatorTeam: String? = null,
    val translationReleaseId: Int? = null,
    val isStormTeam: Boolean = false,
    val regions: List<String> = emptyList(),
    val codeName: String? = null,
    val serialId: String? = null,
    val translationVersion: String? = null,
    val translationType: String? = null,
    val translationProgress: Int? = null,
    val translationNotes: String? = null,
    val fallbackDownloadUrls: List<String> = emptyList(),
    val md5: String? = null,
    val crc: String? = null,
    val fileName: String? = null,
    val gameVersion: String? = null,
    val chdSha1: String? = null,
) {
    val entryKey: String
        get() = "${platform.name}_${sourceKind.name}_${id}_${translationReleaseId ?: 0}"
}

data class SgwUpdateCandidate(
    val localRom: RomEntry,
    val localVersion: String?,
    val remoteEntry: SgwGameEntry,
    val updateReason: SgwUpdateReason,
)

enum class SgwUpdateReason {
    NEWER_VERSION,
    RUSSIAN_TRANSLATION_AVAILABLE,
    TRANSLATION_UPDATE,
}

data class SgwCatalogSnapshot(
    val gbGames: List<SgwGameEntry> = emptyList(),
    val gbcGames: List<SgwGameEntry> = emptyList(),
    val gbaGames: List<SgwGameEntry> = emptyList(),
    val pokemonMiniGames: List<SgwGameEntry> = emptyList(),
    val translations: List<SgwGameEntry> = emptyList(),
    val updates: List<SgwUpdateCandidate> = emptyList(),
    val fetchedAtEpochMs: Long = 0L,
    val errorMessage: String? = null,
) {
    val allMainGames: List<SgwGameEntry>
        get() = gbGames + gbcGames + gbaGames + pokemonMiniGames
}

data class SgwDownloadProgress(
    val entryId: Int,
    val title: String,
    val downloadedBytes: Long,
    val totalBytes: Long,
    val statusText: String,
    val isCompleted: Boolean = false,
    val isError: Boolean = false,
)

data class SgwReplaceResult(
    val success: Boolean,
    val newRomUri: Uri? = null,
    val newFileName: String? = null,
    val migratedSavesCount: Int = 0,
    val migratedStatesCount: Int = 0,
    val errorMessage: String? = null,
    val httpStatusCode: Int? = null,
)

@Serializable
data class SgwInstalledMeta(
    val uriString: String = "",
    val gameId: Int = 0,
    val releaseId: Int = 0,
    val platform: SgwPlatform? = null,
    val version: String = "",
    val translationVersion: String? = null,
    val internalBuild: Int = 0,
    val md5: String? = null,
    val crc32: String? = null,
    val chdSha1: String? = null,
    val isRussian: Boolean = false,
    val isTranslated: Boolean = false,
    val isStormTeam: Boolean = false,
    val translatorTeam: String? = null,
    val fileName: String = "",
    val regions: List<String> = emptyList(),
    val installedAtEpochMs: Long = 0L,
)
