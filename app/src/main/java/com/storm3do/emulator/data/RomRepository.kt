package com.storm3do.emulator.data

import com.storm3do.emulator.utils.StormUserStorage
import android.content.Context
import android.net.Uri
import android.os.Environment
import android.provider.DocumentsContract
import androidx.annotation.StringRes
import androidx.compose.runtime.Composable
import androidx.compose.ui.res.stringResource
import androidx.documentfile.provider.DocumentFile
import com.storm3do.emulator.R
import com.storm3do.emulator.Storm3doApplication
import com.storm3do.emulator.model.RomEntry
import com.storm3do.emulator.sgw.SgwApiClient
import com.storm3do.emulator.sgw.SgwGameEntry
import com.storm3do.emulator.sgw.SgwPlatform
import com.storm3do.emulator.sgw.SgwSourceKind
import com.storm3do.emulator.sgw.SgwVersionMatcher
import com.storm3do.emulator.utils.RemovableStorageHelper
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.withContext
import org.apache.commons.compress.archivers.sevenz.SevenZFile
import ru.stormgames.threedo.NativeCore
import java.io.File
import java.io.FileOutputStream
import java.security.MessageDigest
import java.util.zip.ZipInputStream

object RomRepository {
    private val ROM_EXTENSIONS = setOf("cue", "bin", "iso", "chd", "ccd", "img", "mds", "mdf", "nrg", "m3u")
    private val ARCHIVE_EXTENSIONS = setOf("zip", "7z")
    private val GENERIC_ROM_BASENAMES = setOf("disc", "disk", "game", "rom", "cdrom", "track01", "track 01", "image", "data")
    private val AUTO_DISCOVERY_SUBDIRS = listOf(
        "CONSOLES/Panasonic 3DO Interactive Multiplayer",
        "CONSOLES/Panasonic 3DO",
        "CONSOLES/3DO",
        "CONSOLES/Panasonic M2",
        "CONSOLES/Konami M2",
        "CONSOLES/Atari 3DO Prototype",
    )

    fun isSupportedRomFileName(fileName: String): Boolean {
        val ext = fileName.substringAfterLast('.', "").lowercase()
        return ext in ROM_EXTENSIONS || ext in ARCHIVE_EXTENSIONS
    }
    private const val SGW_STREAM_CACHE_MAX_BYTES = 128L * 1024L * 1024L
    private val VALID_PLATFORMS = setOf(
        NativeCore.PLATFORM_THREEDO_FZ1,
        NativeCore.PLATFORM_PANASONIC_M2,
        NativeCore.PLATFORM_KONAMI_M2,
        NativeCore.PLATFORM_THREEDO_FZ10,
        NativeCore.PLATFORM_ATARI_3DO_PROTO,
    )

    fun getDefaultFallbackRomsDir(context: Context): File =
        StormUserStorage.resolveSubdir(context, "roms")

    fun hasLocalFallbackRoms(context: Context): Boolean {
        val dir = StormUserStorage.resolveSubdir(context, "roms")
        val legacyDir = File(context.getExternalFilesDir(null) ?: context.filesDir, "roms")
        if (legacyDir.isDirectory && legacyDir.listFiles()?.any { f -> f.isFile && f.extension.lowercase() in (ROM_EXTENSIONS + ARCHIVE_EXTENSIONS) } == true) return true
        if (!dir.isDirectory) return false
        return dir.listFiles()?.any { f ->
            f.isFile && f.extension.lowercase() in (ROM_EXTENSIONS + ARCHIVE_EXTENSIONS)
        } == true
    }

    fun getAutoDiscoveredDirs(context: Context? = null): List<File> {
        val gamesRoots = buildList {
            add(File("/storage/emulated/0/GAMES"))
            runCatching { Environment.getExternalStorageDirectory() }.getOrNull()?.let { ext ->
                add(File(ext, "GAMES"))
            }
            if (context != null) {
                for (remRoot in RemovableStorageHelper.getReadableVolumeRoots(context)) {
                    add(File(remRoot, "GAMES"))
                }
            }
        }.distinctBy { runCatching { it.canonicalPath }.getOrDefault(it.absolutePath) }

        val out = mutableListOf<File>()
        val seenPaths = HashSet<String>()
        for (root in gamesRoots) {
            if (!root.isDirectory || !root.canRead()) continue
            for (rel in AUTO_DISCOVERY_SUBDIRS) {
                val dir = File(root, rel)
                if (dir.isDirectory && dir.canRead()) {
                    val key = runCatching { dir.canonicalPath }.getOrDefault(dir.absolutePath)
                    if (seenPaths.add(key)) {
                        out.add(dir)
                    }
                }
            }
        }
        return out
    }

    fun hasAnyScanSource(context: Context): Boolean =
        ThreeDoPrefs.getRomFolders().isNotEmpty() ||
            hasLocalFallbackRoms(context) ||
            getAutoDiscoveredDirs(context).isNotEmpty()

    suspend fun scanFolders(context: Context, forceRescan: Boolean = false): List<RomEntry> = withContext(Dispatchers.IO) {
        val existingByUri = ThreeDoPrefs.getCachedRoms().associateBy { it.uriString }
        val result = mutableListOf<RomEntry>()
        val folders = ThreeDoPrefs.getRomFolders()
        val scannedLocalDirKeys = HashSet<String>()

        for (folderStr in folders) {
            val treeUri = runCatching { Uri.parse(folderStr) }.getOrNull() ?: continue
            if (treeUri.scheme == "file") {
                val dir = treeUri.path?.let { File(it) } ?: continue
                if (dir.isDirectory && dir.canRead()) {
                    val canonical = runCatching { dir.canonicalPath }.getOrDefault(dir.absolutePath)
                    if (scannedLocalDirKeys.add(canonical)) {
                        scanLocalDir(context, dir, existingByUri, result, depth = 0, forceRescan = forceRescan)
                    }
                }
                continue
            }
            val rootDoc = DocumentFile.fromTreeUri(context, treeUri) ?: continue
            if (!rootDoc.exists() || !rootDoc.isDirectory) continue
            scanDocumentDir(
                context = context,
                dir = rootDoc,
                existingByUri = existingByUri,
                out = result,
                depth = 0,
                forceRescan = forceRescan,
            )
        }

        val userRomsDir = StormUserStorage.resolveSubdir(context, "roms")
        if (userRomsDir.isDirectory && userRomsDir.canRead()) {
            val canonical = runCatching { userRomsDir.canonicalPath }.getOrDefault(userRomsDir.absolutePath)
            if (scannedLocalDirKeys.add(canonical)) {
                scanLocalDir(context, userRomsDir, existingByUri, result, depth = 0, forceRescan = forceRescan)
            }
        }
        val fallbackDir = File(context.getExternalFilesDir(null) ?: context.filesDir, "roms")
        if (fallbackDir.isDirectory && fallbackDir.canRead()) {
            val canonical = runCatching { fallbackDir.canonicalPath }.getOrDefault(fallbackDir.absolutePath)
            if (scannedLocalDirKeys.add(canonical)) {
                scanLocalDir(context, fallbackDir, existingByUri, result, depth = 0, forceRescan = forceRescan)
            }
        }

        for (autoDir in getAutoDiscoveredDirs(context)) {
            val canonical = runCatching { autoDir.canonicalPath }.getOrDefault(autoDir.absolutePath)
            if (scannedLocalDirKeys.add(canonical)) {
                scanLocalDir(context, autoDir, existingByUri, result, depth = 0, forceRescan = forceRescan)
            }
        }

        val seenUris = HashSet<String>(result.size)
        val seenPhysicalKeys = HashSet<String>(result.size)
        val deduped = ArrayList<RomEntry>(result.size)
        for (entry in result) {
            val physKeyForTrack = resolvePhysicalPathKey(context, entry.uriString)
            if (physKeyForTrack != null && OpticalManifestHelper.isCompanionTrackForDirectory(File(physKeyForTrack))) continue
            if (!seenUris.add(entry.uriString)) continue
            if (physKeyForTrack != null && !seenPhysicalKeys.add(physKeyForTrack)) continue
            deduped.add(entry)
        }
        ThreeDoPrefs.saveCachedRoms(deduped)
        deduped
    }

    private fun resolvePhysicalPathKey(context: Context, uriString: String): String? {
        val uri = runCatching { Uri.parse(uriString) }.getOrNull() ?: return null
        if (uri.scheme == "file") {
            val p = uri.path ?: return null
            return runCatching { File(p).canonicalPath }.getOrDefault(p)
        }
        if (uri.scheme == "content" && uri.authority == "com.android.externalstorage.documents") {
            val docId = runCatching { DocumentsContract.getDocumentId(uri) }.getOrNull() ?: return null
            if (docId.contains(':')) {
                val volId = docId.substringBefore(':')
                val rel = docId.substringAfter(':').trimStart('/')
                val basePath = RemovableStorageHelper.getRemovableStoragePath(context, volId) ?: return null
                val f = File(basePath, rel)
                return runCatching { f.canonicalPath }.getOrDefault(f.absolutePath)
            }
        }
        return null
    }

    private fun scanLocalDir(
        context: Context,
        dir: File,
        existingByUri: Map<String, RomEntry>,
        out: MutableList<RomEntry>,
        depth: Int,
        forceRescan: Boolean,
    ) {
        if (depth > 8) return
        val children = dir.listFiles() ?: return
        val excludedTracks = OpticalManifestHelper.collectExcludedLocalFileNames(children)
        for (child in children) {
            if (child.isDirectory) {
                scanLocalDir(context, child, existingByUri, out, depth + 1, forceRescan)
                continue
            }
            val name = child.name
            val ext = name.substringAfterLast('.', "").lowercase()
            if (ext !in ROM_EXTENSIONS && ext !in ARCHIVE_EXTENSIONS) continue
            if (name.lowercase() in excludedTracks) continue
            val uri = Uri.fromFile(child)
            val uriStr = uri.toString()
            val isArchive = ext in ARCHIVE_EXTENSIONS
            val childSize = child.length()
            val prev = existingByUri[uriStr]
            if (!forceRescan && prev != null && prev.platform in VALID_PLATFORMS && prev.md5.isNotBlank() && (isArchive || childSize <= 0L || prev.romSize == childSize)) {
                out.add(prev)
                continue
            }
            val inspected = inspectUri(context, uri, name)?.let { fresh ->
                if (prev != null) {
                    fresh.copy(
                        isFavorite = prev.isFavorite,
                        coreOverride = prev.coreOverride,
                        softPatchUri = prev.softPatchUri,
                        customName = prev.customName,
                        lastPlayedEpochMs = prev.lastPlayedEpochMs,
                        totalPlaySeconds = prev.totalPlaySeconds,
                    )
                } else {
                    fresh
                }
            }
            if (inspected != null) {
                out.add(inspected)
            }
        }
    }

    private fun scanDocumentDir(
        context: Context,
        dir: DocumentFile,
        existingByUri: Map<String, RomEntry>,
        out: MutableList<RomEntry>,
        depth: Int,
        forceRescan: Boolean,
    ) {
        if (depth > 8) return
        val children = dir.listFiles()
        val excludedTracks = OpticalManifestHelper.collectExcludedDocFileNames(context, children)
        for (child in children) {
            val childName = child.name ?: continue
            if (child.isDirectory) {
                scanDocumentDir(context, child, existingByUri, out, depth + 1, forceRescan)
                continue
            }
            val ext = childName.substringAfterLast('.', "").lowercase()
            if (ext !in ROM_EXTENSIONS && ext !in ARCHIVE_EXTENSIONS) continue
            if (childName.lowercase() in excludedTracks) continue

            val uriStr = child.uri.toString()
            val isArchive = ext in ARCHIVE_EXTENSIONS
            val childSize = child.length()
            val prev = existingByUri[uriStr]
            if (!forceRescan && prev != null && prev.platform in VALID_PLATFORMS && prev.md5.isNotBlank() && (isArchive || childSize <= 0L || prev.romSize == childSize)) {
                out.add(prev)
                continue
            }

            val inspected = inspectUri(context, child.uri, childName)?.let { fresh ->
                if (prev != null) {
                    fresh.copy(
                        isFavorite = prev.isFavorite,
                        coreOverride = prev.coreOverride,
                        softPatchUri = prev.softPatchUri,
                        customName = prev.customName,
                        lastPlayedEpochMs = prev.lastPlayedEpochMs,
                        totalPlaySeconds = prev.totalPlaySeconds,
                    )
                } else {
                    fresh
                }
            }
            if (inspected != null) {
                out.add(inspected)
            }
        }
    }

    fun resolveDisplayTitleFromParent(rawTitle: String, uri: Uri, fileName: String): String {
        val base = fileName.substringBeforeLast('.').trim()
        val isGeneric = base.lowercase() in GENERIC_ROM_BASENAMES ||
            Regex("""^(?:disc|disk|track)\s*\d+$""", RegexOption.IGNORE_CASE).matches(base)
        if (!isGeneric && rawTitle.isNotBlank()) return rawTitle
        val parent = when (uri.scheme) {
            "file" -> uri.path?.let { File(it).parentFile?.name }
            "content" -> runCatching {
                DocumentsContract.getDocumentId(uri).substringAfter(':', "").substringBeforeLast('/', "").substringAfterLast('/')
            }.getOrNull()
            else -> null
        }?.trim()
        return if (!parent.isNullOrBlank() && parent.lowercase() !in setOf("roms", "3do", "panasonic 3do", "panasonic 3do interactive multiplayer", "download", "downloads")) {
            parent
        } else {
            rawTitle.ifBlank { base }
        }
    }

    fun inspectUri(
        context: Context,
        uri: Uri,
        fileNameHint: String? = null,
    ): RomEntry? {
        val name = fileNameHint ?: resolveFileName(context, uri)
        val ext = name.substringAfterLast('.', "").lowercase()
        val info = if (ext !in ARCHIVE_EXTENSIONS && uri.scheme == "file") {
            val path = uri.path ?: return null
            if (!File(path).isFile) return null
            NativeCore.inspectRomFile(path) ?: return null
        } else if (ext !in ARCHIVE_EXTENSIONS) {
            val headerBytes = runCatching {
                context.contentResolver.openInputStream(uri)?.use { input ->
                    val buf = ByteArray(131072)
                    var off = 0
                    while (off < buf.size) {
                        val n = input.read(buf, off, buf.size - off)
                        if (n <= 0) break
                        off += n
                    }
                    if (off == buf.size) buf else buf.copyOf(off)
                }
            }.getOrNull() ?: return null
            NativeCore.inspectRomBuffer(headerBytes, name) ?: return null
        } else {
            val romBytesPair = runCatching { extractRomBytes(context, uri, name, ext) }.getOrNull() ?: return null
            val (bytes, innerName) = romBytesPair
            NativeCore.inspectRomBuffer(bytes, innerName) ?: return null
        }
        if (info.platform == NativeCore.PLATFORM_NONE) return null

        val resolvedTitle = resolveDisplayTitleFromParent(
            rawTitle = info.title.ifBlank { name.substringBeforeLast('.') },
            uri = uri,
            fileName = name,
        )
        return RomEntry(
            uriString = uri.toString(),
            fileName = name,
            internalTitle = resolvedTitle,
            platform = info.platform,
            gameCode = info.gameCode,
            region = resolveNormalizedRomRegion(info.region, name),
            crc32 = info.crc32,
            md5 = info.md5,
            romSize = info.romSize,
            hwFlags = info.hwFlags,
        )
    }

    fun resolveFileName(context: Context, uri: Uri): String {
        DocumentFile.fromSingleUri(context, uri)?.name?.takeIf { it.isNotBlank() }?.let { return it }
        runCatching {
            context.contentResolver.query(uri, arrayOf(android.provider.OpenableColumns.DISPLAY_NAME), null, null, null)?.use { c ->
                if (c.moveToFirst()) {
                    val idx = c.getColumnIndex(android.provider.OpenableColumns.DISPLAY_NAME)
                    if (idx >= 0) c.getString(idx)?.takeIf { it.isNotBlank() }?.let { return it }
                }
            }
        }
        return uri.lastPathSegment?.substringAfterLast('/') ?: "game.chd"
    }

    private fun extractArchiveToDir(context: Context, uri: Uri, ext: String, targetDir: File): File? {
        targetDir.mkdirs()
        val extracted = mutableListOf<File>()
        if (ext == "zip") {
            context.contentResolver.openInputStream(uri)?.use { stream ->
                ZipInputStream(stream.buffered()).use { zis ->
                    while (true) {
                        val entry = zis.nextEntry ?: break
                        if (entry.isDirectory) continue
                        val baseName = entry.name.replace('\\', '/').substringAfterLast('/').trim()
                        val eExt = baseName.substringAfterLast('.', "").lowercase()
                        if (eExt in ROM_EXTENSIONS && baseName.isNotBlank()) {
                            val outFile = File(targetDir, baseName.replace(Regex("[\\\\/:*?\"<>|]"), "_"))
                            FileOutputStream(outFile, false).use { out ->
                                zis.copyTo(out, bufferSize = 65536)
                                out.flush()
                            }
                            if (outFile.length() > 0L) extracted.add(outFile)
                        }
                    }
                }
            }
        } else if (ext == "7z") {
            val tmpArchive = File.createTempFile("storm_3do_", ".7z", context.cacheDir)
            try {
                context.contentResolver.openInputStream(uri)?.use { input ->
                    FileOutputStream(tmpArchive, false).use { output ->
                        input.copyTo(output, bufferSize = 65536)
                        output.flush()
                    }
                } ?: return null
                SevenZFile.builder().setFile(tmpArchive).get().use { sz ->
                    while (true) {
                        val entry = sz.nextEntry ?: break
                        if (entry.isDirectory) continue
                        val baseName = entry.name.replace('\\', '/').substringAfterLast('/').trim()
                        val eExt = baseName.substringAfterLast('.', "").lowercase()
                        if (eExt in ROM_EXTENSIONS && baseName.isNotBlank()) {
                            val outFile = File(targetDir, baseName.replace(Regex("[\\\\/:*?\"<>|]"), "_"))
                            sz.getInputStream(entry).use { input ->
                                FileOutputStream(outFile, false).use { out ->
                                    input.copyTo(out, bufferSize = 65536)
                                    out.flush()
                                }
                            }
                            if (outFile.length() > 0L) extracted.add(outFile)
                        }
                    }
                }
            } finally {
                tmpArchive.delete()
            }
        }
        return extracted.firstOrNull { it.extension.equals("m3u", ignoreCase = true) }
            ?: extracted.firstOrNull { it.extension.equals("cue", ignoreCase = true) }
            ?: extracted.firstOrNull { it.extension.equals("ccd", ignoreCase = true) }
            ?: extracted.firstOrNull { it.extension.equals("mds", ignoreCase = true) }
            ?: extracted.firstOrNull { it.extension.equals("chd", ignoreCase = true) }
            ?: extracted.firstOrNull { it.extension.equals("iso", ignoreCase = true) }
            ?: extracted.firstOrNull()
    }

    suspend fun materializeRomToCache(context: Context, rom: RomEntry): File? = withContext(Dispatchers.IO) {
        if (rom.isCloudSgw) {
            return@withContext materializeCloudSgwRom(context, rom)
        }
        val uri = Uri.parse(rom.uriString)
        val ext = rom.fileName.substringAfterLast('.', "").lowercase()
        if (ext !in ARCHIVE_EXTENSIONS) {
            if (uri.scheme == "file" || uri.scheme == null) {
                val direct = uri.path?.let(::File)
                if (direct != null && direct.isFile && direct.canRead()) {
                    return@withContext direct
                }
            }
            val physKey = resolvePhysicalPathKey(context, rom.uriString)
            if (physKey != null) {
                val physFile = File(physKey)
                if (physFile.isFile && physFile.canRead()) {
                    return@withContext physFile
                }
            }
            val cacheDir = File(context.cacheDir, "active_roms").apply { mkdirs() }
            val safeName = rom.fileName.replace(Regex("[^A-Za-z0-9._-]"), "_")
            val outFile = File(cacheDir, safeName)
            if (outFile.isFile && rom.romSize > 0L && outFile.length() == rom.romSize) {
                return@withContext outFile
            }
            return@withContext runCatching {
                context.contentResolver.openInputStream(uri)?.use { input ->
                    FileOutputStream(outFile, false).use { output ->
                        input.copyTo(output, bufferSize = 65536)
                        output.flush()
                    }
                } ?: return@withContext null
                outFile.takeIf { it.isFile && it.length() > 0L }
            }.getOrNull()
        }
        val cacheDir = File(context.cacheDir, "active_roms").apply { mkdirs() }
        val keyDir = File(cacheDir, "arc_${getRomStorageKey(rom)}")
        val existingPrimary = keyDir.listFiles()?.let { files ->
            files.firstOrNull { it.isFile && it.extension.equals("m3u", ignoreCase = true) }
                ?: files.firstOrNull { it.isFile && it.extension.equals("cue", ignoreCase = true) }
                ?: files.firstOrNull { it.isFile && it.extension.equals("ccd", ignoreCase = true) }
                ?: files.firstOrNull { it.isFile && it.extension.equals("mds", ignoreCase = true) }
                ?: files.firstOrNull { it.isFile && it.extension.equals("chd", ignoreCase = true) }
                ?: files.firstOrNull { it.isFile && it.extension.equals("iso", ignoreCase = true) }
                ?: files.firstOrNull { it.isFile && it.extension.lowercase() in ROM_EXTENSIONS }
        }
        if (existingPrimary != null && existingPrimary.length() > 0L) {
            return@withContext existingPrimary
        }
        keyDir.deleteRecursively()
        runCatching { extractArchiveToDir(context, uri, ext, keyDir) }.getOrNull()
    }

    private suspend fun materializeCloudSgwRom(context: Context, rom: RomEntry): File? {
        if (rom.sgwDownloadUrl.isBlank()) return null
        val cacheDir = File(context.cacheDir, "sgw_stream_cache").apply { mkdirs() }
        val cacheKey = "${rom.platform}_${rom.sgwGameId}_${rom.sgwReleaseId}"
        val existingCached = cacheDir.listFiles()?.firstOrNull { f ->
            f.isFile && f.length() > 0L && f.name.startsWith("${cacheKey}_") && !f.name.endsWith(".part")
        }
        if (existingCached != null) {
            runCatching { existingCached.setLastModified(System.currentTimeMillis()) }
            return existingCached
        }

        val sgwPlatform = SgwPlatform.fromNativePlatform(rom.platform)
        val entry = SgwGameEntry(
            id = rom.sgwGameId,
            title = rom.displayTitle,
            normalizedTitle = SgwVersionMatcher.normalizeTitle(rom.cleanTitleBeforeYear),
            platform = sgwPlatform,
            version = rom.sgwTranslationVersion ?: "1.0",
            releaseYear = null,
            fileSizeBytes = rom.romSize,
            coverUrl = rom.sgwCoverUrl,
            downloadUrl = rom.sgwDownloadUrl,
            fallbackDownloadUrl = rom.sgwFallbackDownloadUrls.firstOrNull(),
            sourceKind = if (rom.sgwReleaseId > 0) SgwSourceKind.TRANSLATION else SgwSourceKind.MAIN_CATALOG,
            hasTranslation = rom.sgwReleaseId > 0,
            translatorTeam = rom.sgwTranslatorTeam,
            translationReleaseId = rom.sgwReleaseId.takeIf { it > 0 },
            isStormTeam = rom.sgwIsStormTeam,
            translationVersion = rom.sgwTranslationVersion,
            translationType = rom.sgwTranslationType,
            translationProgress = rom.sgwTranslationProgress,
            fallbackDownloadUrls = rom.sgwFallbackDownloadUrls,
            md5 = rom.md5.takeIf { it.isNotBlank() },
            fileName = rom.fileName,
        )
        val safeDownloadName = rom.fileName.replace(Regex("[^A-Za-z0-9._-]"), "_")
        val partFile = File(cacheDir, "${cacheKey}_${safeDownloadName}.part")
        val outcome = SgwApiClient.downloadWithResume(
            entry = entry,
            partFile = partFile,
            onProgress = { _, _ -> },
            isCancelled = { false },
        )
        if (!outcome.success || !partFile.isFile || partFile.length() <= 0L) {
            partFile.delete()
            return null
        }

        val resolvedName = outcome.suggestedFileName?.takeIf { it.isNotBlank() } ?: rom.fileName
        val ext = resolvedName.substringAfterLast('.', "").lowercase()
        val outFile = if (ext in ARCHIVE_EXTENSIONS) {
            val arcDir = File(cacheDir, "${cacheKey}_arc").apply { deleteRecursively() }
            val extracted = runCatching {
                extractArchiveToDir(context, Uri.fromFile(partFile), ext, arcDir)
            }.getOrNull()
            partFile.delete()
            extracted ?: return null
        } else {
            val safeInner = resolvedName.replace(Regex("[^A-Za-z0-9._-]"), "_")
            val target = File(cacheDir, "${cacheKey}_${safeInner}")
            if (target.exists()) target.delete()
            if (!partFile.renameTo(target)) {
                partFile.inputStream().use { input ->
                    FileOutputStream(target, false).use { out ->
                        input.copyTo(out, bufferSize = 65536)
                        out.flush()
                    }
                }
                partFile.delete()
            }
            target
        }
        runCatching { outFile.setLastModified(System.currentTimeMillis()) }
        trimSgwStreamCache(cacheDir, protectedFile = outFile)
        return outFile
    }

    private fun trimSgwStreamCache(cacheDir: File, protectedFile: File? = null) {
        val files = cacheDir.listFiles()?.filter { it.isFile }?.sortedBy { it.lastModified() } ?: return
        var totalBytes = files.sumOf { it.length() }
        for (f in files) {
            if (totalBytes <= SGW_STREAM_CACHE_MAX_BYTES) break
            if (protectedFile != null && f.absolutePath == protectedFile.absolutePath) continue
            val len = f.length()
            if (f.delete()) {
                totalBytes -= len
            }
        }
    }

    suspend fun deleteLocalRomFile(context: Context, rom: RomEntry): Boolean = withContext(Dispatchers.IO) {
        if (rom.isCloudSgw) return@withContext false
        val uri = runCatching { Uri.parse(rom.uriString) }.getOrNull() ?: return@withContext false
        val deleted = when (uri.scheme) {
            null, "file" -> {
                val p = uri.path ?: rom.uriString
                File(p).delete()
            }
            else -> {
                val docDeleted = runCatching {
                    DocumentFile.fromSingleUri(context, uri)?.delete() == true
                }.getOrDefault(false)
                if (docDeleted) {
                    true
                } else {
                    val contractDeleted = runCatching {
                        DocumentsContract.deleteDocument(context.contentResolver, uri)
                    }.getOrDefault(false)
                    if (contractDeleted) {
                        true
                    } else {
                        val phys = resolvePhysicalPathKey(context, rom.uriString)
                        phys != null && File(phys).delete()
                    }
                }
            }
        }
        if (deleted) {
            val remaining = ThreeDoPrefs.getCachedRoms().filterNot { it.uriString == rom.uriString }
            ThreeDoPrefs.saveCachedRoms(remaining)
            ThreeDoPrefs.removeSgwInstalledMeta(rom.uriString)
        }
        deleted
    }

    suspend fun materializeUriToCache(context: Context, uri: Uri, prefix: String): File? = withContext(Dispatchers.IO) {
        val name = resolveFileName(context, uri).replace(Regex("[^A-Za-z0-9._-]"), "_")
        val dir = File(context.cacheDir, prefix).apply { mkdirs() }
        val outFile = File(dir, name)
        runCatching {
            context.contentResolver.openInputStream(uri)?.use { input ->
                FileOutputStream(outFile).use { output -> input.copyTo(output) }
            } ?: return@withContext null
            outFile
        }.getOrNull()
    }

    private fun readUpTo(stream: java.io.InputStream, maxBytes: Int = 131072): ByteArray {
        val buf = ByteArray(maxBytes)
        var off = 0
        while (off < maxBytes) {
            val n = stream.read(buf, off, maxBytes - off)
            if (n <= 0) break
            off += n
        }
        return if (off == buf.size) buf else buf.copyOf(off)
    }

    private fun extractRomBytes(context: Context, uri: Uri, name: String, ext: String): Pair<ByteArray, String>? {
        if (ext == "zip") {
            context.contentResolver.openInputStream(uri)?.use { stream ->
                ZipInputStream(stream.buffered()).use { zis ->
                    while (true) {
                        val entry = zis.nextEntry ?: break
                        if (entry.isDirectory) continue
                        val eExt = entry.name.substringAfterLast('.', "").lowercase()
                        if (eExt in ROM_EXTENSIONS) {
                            return readUpTo(zis) to entry.name.substringAfterLast('/')
                        }
                    }
                }
            }
            return null
        }

        if (ext == "7z") {
            val tmpArchive = File.createTempFile("storm_3do_", ".7z", context.cacheDir)
            try {
                context.contentResolver.openInputStream(uri)?.use { input ->
                    FileOutputStream(tmpArchive, false).use { output ->
                        input.copyTo(output, bufferSize = 65536)
                        output.flush()
                    }
                } ?: return null
                SevenZFile.builder().setFile(tmpArchive).get().use { sz ->
                    while (true) {
                        val entry = sz.nextEntry ?: break
                        if (entry.isDirectory) continue
                        val eExt = entry.name.substringAfterLast('.', "").lowercase()
                        if (eExt in ROM_EXTENSIONS) {
                            val header = sz.getInputStream(entry).use { readUpTo(it) }
                            return header to entry.name.substringAfterLast('/')
                        }
                    }
                }
            } finally {
                tmpArchive.delete()
            }
            return null
        }

        val bytes = context.contentResolver.openInputStream(uri)?.use { readUpTo(it) } ?: return null
        return bytes to name
    }

    fun getRomStorageKey(rom: RomEntry): String {
        val seed = if (rom.md5.isNotBlank()) rom.md5 else rom.uriString
        val md = MessageDigest.getInstance("SHA-1").digest(seed.toByteArray())
        return md.take(12).joinToString("") { "%02x".format(it) }
    }

    fun getSaveDir(context: Context): File =
        StormUserStorage.resolveSubdir(context, "saves")

    fun getStateDir(context: Context): File =
        StormUserStorage.resolveSubdir(context, "states")

    fun getSramFile(context: Context, rom: RomEntry): File =
        File(getSaveDir(context), "${getRomStorageKey(rom)}.sav")

    fun getStateFile(context: Context, rom: RomEntry, slot: Int): File =
        File(getStateDir(context), "${getRomStorageKey(rom)}_slot$slot.ss")

    fun getStateThumbFile(context: Context, rom: RomEntry, slot: Int): File =
        File(getStateDir(context), "${getRomStorageKey(rom)}_slot$slot.png")

    fun updateRomInCache(uriString: String, transform: (RomEntry) -> RomEntry): List<RomEntry> {
        val current = ThreeDoPrefs.getCachedRoms()
        val updated = current.map { entry ->
            if (entry.uriString == uriString) transform(entry) else entry
        }
        ThreeDoPrefs.saveCachedRoms(updated)
        return updated
    }

    @StringRes
    fun regionRes(rawRegion: String): Int? = when (rawRegion.trim().lowercase()) {
        "usa", "us", "u" -> R.string.region_usa
        "europe", "eur", "eu", "e" -> R.string.region_europe
        "japan", "jpn", "jp", "j" -> R.string.region_japan
        "russia", "rus", "ru" -> R.string.region_russia
        "world", "ww", "wld", "w" -> R.string.region_world
        else -> null
    }

    private fun canonicalRegionCode(rawRegion: String): String = when (rawRegion.trim().uppercase()) {
        "USA", "US", "U" -> "USA"
        "EUROPE", "EUR", "EU", "E" -> "EUR"
        "JAPAN", "JPN", "JP", "J" -> "JPN"
        "RUSSIA", "RUS", "RU", "R" -> "RUS"
        "KOREA", "KOR", "KR" -> "KOR"
        "CHINA", "CHN", "CN" -> "CHN"
        "GERMANY", "GER", "DE" -> "GER"
        "FRANCE", "FRA", "FR" -> "FRA"
        "ITALY", "ITA", "IT" -> "ITA"
        "SPAIN", "SPA", "ES" -> "SPA"
        "AUSTRALIA", "AUS", "AU" -> "AUS"
        "TAIWAN", "TWN", "TW" -> "TWN"
        "WORLD", "WW", "WLD", "W", "" -> "WW"
        else -> rawRegion.trim().uppercase()
    }

    fun localizeRegion(rawRegion: String): String {
        val resId = regionRes(rawRegion)
        return if (resId != null) Storm3doApplication.appString(resId) else canonicalRegionCode(rawRegion)
    }

    @Composable
    fun localizedRegion(rawRegion: String): String {
        val resId = regionRes(rawRegion)
        return if (resId != null) stringResource(resId) else canonicalRegionCode(rawRegion)
    }

    internal fun resolveNormalizedRomRegion(headerRegion: String, fileName: String): String {
        val u = fileName.uppercase()
        if ("[RUS]" in u || "[M. RUS]" in u || "(RU)" in u || "[RU]" in u || "(RUSSIA)" in u) {
            return "RUS"
        }
        val clean = headerRegion.trim()
        if (clean.isBlank() || clean.equals("WW", ignoreCase = true) ||
            clean.equals("WLD", ignoreCase = true) || clean.equals("World", ignoreCase = true)
        ) {
            return detectRegionFallback(fileName)
        }
        return clean
    }

    private fun detectRegionFallback(fileName: String): String {
        val u = fileName.uppercase()
        return when {
            "[RUS]" in u || "[M. RUS]" in u || "(RU)" in u || "[RU]" in u || "(RUS" in u || "(RUSSIA" in u -> "RUS"
            "(USA" in u || "(U)" in u || "[U]" in u || "[US]" in u -> "USA"
            "(EUR" in u || "(E)" in u || "[E]" in u || "[EU]" in u || "(EUROPE" in u -> "EUR"
            "(JPN" in u || "(JAPAN" in u || "(J)" in u || "[J]" in u || "[JP]" in u -> "JPN"
            "(AUS" in u || "(AUSTRALIA" in u || "(A)" in u -> "AUS"
            "(GER" in u || "(GERMANY" in u -> "GER"
            "(FRA" in u || "(FRANCE" in u -> "FRA"
            "(ITA" in u || "(ITALY" in u -> "ITA"
            "(SPA" in u || "(SPAIN" in u -> "SPA"
            else -> "WW"
        }
    }
}
