RETRO IMAGER WIN9X v1.18
=======================
Run RETROIMG.EXE directly inside Windows 95/98/98 SE.
Windows 95A operation was confirmed by the user on a previous build;
this revision has not been independently tested on physical Win9x hardware.
Windows ME has not been confirmed.
Keep DISK16.DLL in the same directory. It is a Win16 Windows
compatibility DLL, not a DOS application. No restart into DOS,
.NET, installer, or external runtime is needed.

VERSION 1.18 - WIN9X
- Renamed to Retro Imager Win9x; executable is RETROIMG.EXE.
- FTP destination folder has a Browse... button. Enter the server IP,
  port, username and password, then click Browse to list directories.
  Double-click a folder or select it and click Open to enter it.
  Up moves to the parent. Use selected chooses the highlighted directory;
  Use current chooses the current directory. Cancel leaves the field intact.
- Browsing uses a separate read-only FTP session and respects the selected
  passive/active mode. It closes before the upload starts. Server permissions
  determine which folders are visible and accessible.
- Manual destination entry is still supported. The successful upload
  remembers the destination per server and username as before.
- Folder navigation and existing regression tests passed using host-side
  mocks; physical NAS and Win9x runtime tests remain to be performed.

VERSION 1.17 - WIN9X
- FTP dialog has a separate Destination folder field. Enter an existing
  FTP-visible NAS folder, e.g. /Backups/Retro PCs, and a simple filename
  such as win98.img. A relative folder such as Retro PCs also works if
  it is inside the FTP login folder. Blank uses the login directory.
  Use forward slashes; this is not a Windows UNC or physical NAS path.
- The program changes the FTP working directory immediately after login,
  before file existence checks or creating partial files. If the folder
  is absent or inaccessible, it aborts with the WinINet error code and
  never falls back to the login folder. BIN/CUE pairs are both sent to
  that folder. When Destination folder is blank, previous filename
  paths remain supported.
- The last successful folder is remembered per server IP and username
  (up to 10 combinations), in RETRODIR.DAT in the Windows directory.
  Existing RETROFTP.DAT IP/username history is preserved. Passwords are
  not persisted in either file. Delete RETRODIR.DAT with the imager
  closed to reset folder history without removing existing IP/users.
- Temporarily disables the Windows screen saver during imaging, clone,
  verification, FTP and partition operations. Restores the prior state
  on normal completion, cancellation, failure or application exit.
  When available, the thread also requests display/system wakefulness.
  Settings are not written permanently; if Windows or the imager is
  forcibly terminated during a job, check Display Properties afterward.
- Host tests for folder validation, saved per-user destination,
  directory selection ordering and screen-saver lifecycle passed;
  existing HDD and optical test suite passed again. Actual NAS and
  screen-saver behavior have not been independently hardware-tested.

PREVIOUS VERSION 1.16 - WINDOWS 98 (MIXED-MODE CD PREVIEW)
- Fixes v1.15 rejection of game CDs with more than one track, and
  relaxes the overly strict single-track READ CAPACITY comparison.
- Reads the full CD TOC. Mixed-mode/multitrack CDs, audio-only CDs
  and recognized single Mode 2 tracks automatically use raw 2352-byte
  BIN/CUE. A normal single Mode 1 data track still uses ISO/IMG.
- Select your optical drive, select FTP destination and click Clone.
  Enter a base filename such as game.iso or game.bin. If raw format is
  needed, the confirmation lists game.bin AND game.cue, and both are
  streamed/sent to the same server folder. Keep both together. Each
  is uploaded to a temporary name, length-checked and then renamed.
  If the second rename fails, the program reports the retained CUE
  temporary name; do not use an incomplete pair.
- For a local backup, click Read image. The program detects the format
  before opening the Save dialog and creates both BIN and CUE if needed.
  Existing files are not overwritten. Local Verify compares BIN bytes.
- CUE index 01 track starts and MODE1/MODE2/AUDIO types come from the
  drive TOC and raw sector headers. Raw sectors include readable audio
  and data; audio sample accuracy depends on the drive. Index 00 /
  exact pregap metadata, lead-in/out, subchannels, multisession and
  protected/unreadable sectors are not fully preserved/supported.
  This is a practical image, not a forensic or preservation-grade dump.
- The ASPI drive must support MMC READ CD raw reads. Host synthetic
  mixed-mode, single Mode 2, DVD, audio CD, retry, CUE and existing
  HDD/FTP history tests passed; physical Win98 hardware is untested.

PREVIOUS VERSION 1.15 - WINDOWS 98 (OPTICAL PREVIEW)
- Insert a standard data CD or DVD and click Refresh. The source dropdown
  lists CD/DVD devices detected through the Windows ASPI manager. A
  drive letter is included when the ASPI/Windows device mapping can be
  confirmed; otherwise the model and adapter:target:LUN identify it.
- Select the CD/DVD source, leave the lower destination unselected,
  and click Read image. Choose a new .ISO or .IMG filename. These are
  identical 2048-byte user-data-sector images, including bootable data
  disc contents. Existing files are not overwritten.
- To send directly to your FTP server, select FTP server in the lower
  dropdown and click Clone (or Read image). Use a new disc.iso filename.
  Saved FTP IPs and usernames from v1.14 continue to work. It streams
  2048-byte logical blocks directly, with no local staging. A large DVD
  can exceed FAT32's 4 GiB minus one byte limit; direct FTP has 64-bit
  remote length checking. Use NTFS or another large-file filesystem
  on the receiver. Win98 WinINet transfers above 4 GiB are untested.
- To verify a LOCAL disc image, leave the optical source selected and
  click Verify, then choose the saved file. Every byte is reread and
  compared. FTP checks remote file length only, not content.
- Shows overall percentage, optical block count, MiB, average speed
  and ETA. Failed optical reads are retried up to three attempts; it
  stops on unreadable, changed or missing media rather than silently
  filling blocks with zeros. The drive is locked during imaging and
  released afterward. Cancel takes effect between drive commands.
- Requires a working WNASPI32.DLL / APIX.VXD Windows 98 ASPI stack and
  an ATAPI/SCSI optical drive exposed to ASPI (standard LUN 0).
  If no CD/DVD appears, check ASPI installation and click Refresh.
  No third-party driver is bundled. Existing BIOS disk functions are
  unchanged and do not require ASPI.
- Supports single data-track CDs and recognized DVDs with 2048-byte
  logical blocks. Audio CDs, multi-track/mixed-mode CDs, raw BIN/CUE,
  disc copy protection/decryption, and disc burning are NOT supported.
  Local images >=4 GiB are refused; FTP is the large-DVD route.
- Optical source routing, data-CD validation, retry behavior and
  64-bit DVD size arithmetic passed host mock tests; previous HDD
  safety, FAT and FTP history tests also passed. Actual ASPI/Win98
  hardware and FTP runtime have NOT been tested here.

PREVIOUS VERSION 1.14 - WINDOWS 98
- FTP server IP and username are editable dropdowns, newest first.
  A successful upload remembers the IP/username pair across restarts.
  Selecting a remembered IP restores the last successful user for it.
  You may also type a new IP or choose/type a different username.
- Keeps up to 10 unique successful IP/username combinations in
  RETROFTP.DAT in the Windows directory. Delete that file with the
  imager closed to clear history. Passwords are never saved.
- v1.13 did not store FTP history: enter your details once in v1.14.
  The remote filename, port and passive mode retain their prior defaults.
- Network transfer and physical disk safety logic are unchanged.
- Host tests and binary build verified; Win98 runtime not tested here.

PREVIOUS VERSION 1.13 - WINDOWS 98
- BIOS disk lists display Windows drive letters when the FAT volume
  identity uniquely matches a detected disk. More than one mounted
  partition may have letters on the same disk. Unmatched or duplicate
  volume identities remain labelled unknown/ambiguous. Refresh after
  device changes and restart Windows after a raw disk write.
- Destination list now includes "FTP server (IP address)".
  Choose Image file as source and Browse to a file, or choose physical
  BIOS disk as source. Select FTP destination and click Clone (or
  Read image). Enter IPv4 address, port (21 by default), user, password,
  and remote filename. Passive FTP is selected by default.
- Existing local files upload verbatim; physical source disks stream a
  complete raw IMG directly to the FTP server without local staging.
  FTP does not write to a physical destination disk. If you are
  streaming a physical disk, uncheck Skip free FAT clusters. For a live
  Windows source, close other programs; no snapshot is created.
- FTP is plain, unencrypted FTP only, intended for a trusted LAN.
  Passwords are entered in a password field and not saved by the app.
  WININET.DLL must be installed. No SFTP or FTPS support.
- The client uploads to a temporary .partial name, checks server-reported
  file length, and then renames it. A matching remote name found by the
  server is refused. Choose a new remote name; incomplete directory
  listings or a server race may prevent detecting an existing name.
  If cancelled or verification/rename fails, a partial file may remain.
  Size verification is NOT cryptographic or content verification.
- New FTP and letter-mapping code compiled and input/routing mock tests
  passed. Local safety, smart clone, formatting and expansion tests
  passed again. Real Windows 98 FTP/WinINet, hardware mapping and USB
  operation require testing. Existing local smart cloning is unchanged.
  Compact source-backup/compression is NOT included in this release.

PREVIOUS VERSION 1.11 - WINDOWS 98
- Clone / read source list now offers "Image file (.IMG)" as its first
  choice, followed by physical BIOS disks. The lower Write destination
  list always contains physical BIOS disks. Refresh clears the destination
  and defaults the source to Image file to prevent accidental cloning.
- To clone a file from Desktop: choose Image file (.IMG), click Browse,
  navigate to Desktop and open the .IMG file. Select the USB BIOS disk
  by capacity/number in Write destination. Click Clone. If no filename
  is entered, Clone opens the file picker. Restore is equivalent.
- Browse opens an existing image and automatically selects Image file.
  Read image still asks for a new filename and needs a physical source.
  Verify uses a physical source disk and an existing IMG path.
- Skip free FAT clusters now works for image-to-disk cloning too
  (single primary FAT16/FAT32, matching FAT copies). No changes to raw
  image format. Do not combine Skip free with Expand. For a basic
  exact restore, leave both boxes unchecked.
- Same protected destination check and exclusive lock as v1.10. All
  written sectors verified. Select the actual USB BIOS disk only;
  every existing partition and file on that USB may be overwritten.
- Mock dropdown/source routing, destination safety, FAT16/FAT32
  formatting, smart clone and expansion tests passed. Windows 98
  USB hardware locking and actual GUI interaction remain untested.

PREVIOUS VERSION 1.10 - WINDOWS 98
- Restore now uses the LOWER "Write destination" selector, like Clone
  and Partition. The upper selector is for Read, Verify and Clone source.
- Fixes overly conservative detection for BIOS-visible USB devices and
  disks with unknown partition formats: if the selected destination
  cannot directly be mapped against a protected volume, the program
  requires a unique positive mapping of that volume to a DIFFERENT BIOS
  disk, with different capacity and MBR. Known matches and unresolved
  mappings remain blocked. Checks are repeated after obtaining an
  exclusive level-0 physical lock, before any restore writes.
- Example: image C:\My Documents\500mb.img, lower destination BIOS
  81h (3804 MiB), then Restore. Make absolutely sure the lower disk is
  the USB; all existing USB contents will be overwritten.
- Leave Expand unchecked for an exact 500 MB restore. FAT16 expansion
  cannot extend a FAT16 partition over 2 GiB; FAT32 images can expand
  if the single-FAT-partition layout is supported.
- Windows-only USB devices without a BIOS disk number cannot be
  directly restored by this BIOS-based edition. Do not bypass failed
  mapping or locking checks.
- Mock disk safety tests, FAT16/FAT32 quick format and smart clone
  tests and partition expansion tests passed. Actual Windows 98 BIOS
  USB write/lock behavior remains untested on hardware.

PREVIOUS VERSION 1.9 - WINDOWS 98
- Two disk selectors: upper = image source/verify/restore disk or clone
  source; lower = direct clone or partition destination. Restore from
  an IMG still writes to the UPPER selector, as in v1.8.
- Clone directly between BIOS disks; no intermediate IMG needed.
  Both disks are identified by BIOS number/capacity. Target must be
  at least as large as source. Full raw clone copies every sector,
  committing the MBR last. Every written sector is read back.
- "Expand single FAT partition" reuses the validated expansion core
  to resize a single FAT16/FAT32 partition on a larger clone target.
- "Skip free clusters (clone only)" skips unallocated FAT16/FAT32
  data clusters. It requires an offline source with two matching FATs
  and exactly one primary FAT partition. All allocated clusters and
  metadata are copied, as are sectors outside the FAT data area.
  Target may contain old data in skipped space. Not a forensic clone.
  The destination must still be at least as large as the source.
  Do not combine with expansion. No compressed image format added:
  raw .IMG files retain BlueSCSI/other imager compatibility.
- Active Windows/C: may be cloned only using full raw copy after an
  explicit live-read warning. A running system is not a snapshot.
  Smart clone and expansion require an exclusively locked non-system
  source. Destination requires an exclusive level-0 lock.
- Partition opens a four-slot MBR overview for the LOWER selector,
  with options to replace all existing partitions with one quick-
  formatted primary FAT16 (up to 2 GiB) or FAT32 (up to 32 GiB)
  non-system partition. Enter a partition size in MiB, or 0 for full
  capacity. Existing partitions are NOT preserved. Clear MBR replaces
  the entire MBR with an empty table; it does not securely erase data.
  No OS or bootloader is installed. Restart Windows after writing.
- New destructive operations refuse active/uncertain Windows/C:
  destinations. Clone refuses identical MBRs to guard against BIOS
  aliases, even if they are genuinely separate previously cloned disks.
- Direct clone and partition code compiled for i386. Host synthetic
  FAT16/FAT32 format and smart-clone tests passed, including rejection
  of mismatched FATs before writing. FAT expansion tests passed again.
  Actual Windows 98 SCSI, BlueSCSI, BIOS I/O, GUI and locking paths
  require hardware testing. Use spare destination hardware first.

PREVIOUS VERSION 1.8
- Read image and Verify may access the active Windows/C: disk after
  an explicit live-access warning, without exclusive locking.
- Backup requires the image volume to be identified as separate
  from the source physical disk. Same-disk or ambiguous destinations
  are blocked. Existing images are never overwritten.
- Restore still refuses active Windows/C: disks and uncertain mapping.
- Live imaging is NOT a filesystem snapshot; Windows can write during
  backup. Close applications; use an offline backup for reliable
  recovery. Verify may report differences as the running disk changes.
- Live BIOS reads have not been tested on physical Windows 98 hardware.

PREVIOUS VERSION 1.7
- Read image opens Save As automatically. Choose a new filename
  and folder; Cancel returns without starting the read.
- Separate overall and current-stage progress bars show exact
  completed/total sectors, last processed LBA and average KiB/s.
- Expanded restore reports boot tracks, FATs, filesystem data,
  and (when reclustering) short filenames and directory entries.
- The overall counter uses verified write workload, not card size.
  FAT preflight displays its own stage progress before writing.
- Physical disk bridge DLL and resize/write algorithms unchanged.

PREVIOUS VERSION 1.6
The expansion operation now counts all verified sectors written
against the exact total workload calculated during preflight,
including FAT copies, files, directories and the final MBR.
Per-file progress no longer resets the overall percentage.
Backup, restore and verify display overall percentage, holding
100% until successful completion. The DLL is unchanged.
Exact planned-vs-actual write counts passed all three expansion tests.

PREVIOUS VERSION 1.5
Checks the SELECTED physical disk against Windows logical FAT volume
serial numbers rather than requiring every BIOS disk to map exactly.
If read-only backup/verify mapping remains inconclusive, the user
may confirm that Windows, C: and the image file are on other physical
disks. This requires a level-0 physical lock. Known serial matches
are blocked; destructive restore never overrides ambiguous mapping.
The DLL is unchanged from v1.4. FAT16/32 ID parsing tests passed.

PREVIOUS VERSION 1.4
Adds legacy CHS geometry, read and write support for BIOS disks
without EDD. Uses documented Win16 KERNEL GlobalDOSAlloc and
GlobalDOSFree for BIOS transfer memory instead of DPMI allocation.
The compiled NE far-call import relocations were verified; CHS
address encoding round-trip tests passed. If no disks are detected,
a diagnostic reports both EDD and CHS results, first-sector read
results and the bridge argument/buffer sanity check. Actual Win98
BIOS I/O still requires a hardware test.

PREVIOUS VERSION 1.3
Windows 95/98 deliberately rejects ordinal-only KERNEL32 lookups
through GetProcAddress. This build links LoadLibrary16, FreeLibrary16
and GetProcAddress16 at ordinals 35, 36 and 37 directly through the
PE import table, verified by inspecting the compiled executable.
This addresses the observed B01 error. Runtime remains unverified.

PREVIOUS VERSION 1.2
The Win9x thunk lookup now tries the documented uppercase MAPLS and
UNMAPLS export names as well as mixed-case alternatives. The Win16 DLL
header is also revised. If startup still fails, note the B00-B06
error code and full message; B03 means the DLL is missing.

BACK UP A COMPLETE HDD OR CF CARD
1. Prefer a SECONDARY source disk and boot Windows from another disk.
   Alternatively select the running Windows disk for a live read.
   Save the image on a DIFFERENT physical disk.
2. Run RETROIMG.EXE. In the drive list, select the source by BIOS
   number and capacity. 80h is commonly the first BIOS disk.
3. Click Read image. Choose a new filename and location in Save As
   (e.g. D:\BACKUP.IMG when reading C:). Existing files are not overwritten.
4. The read captures the physical disk, including
   MBR, all partitions, boot sectors and unused sectors.
5. To compare a raw backup with the original, click Verify.
   The disk and image must have identical capacities.

RESTORE AND EXPAND TO A LARGER CARD
1. Attach a separate target CF card or HDD. Select its BIOS number.
2. Select your existing .IMG backup.
3. Check "Expand single FAT partition to fill target on restore".
4. Click Restore. The confirmation displays original and new
   partition size and cluster size. Read it carefully.
5. The utility recreates the single primary FAT16/FAT32 partition
   to use all BIOS-visible card capacity (except the MBR gap and
   filesystem overhead). It does not create a second partition.
6. Restart Windows before accessing a restored disk. Run ScanDisk
   on the restored card. Try the card in the intended computer.
   Bootability depends on the original bootloader and target BIOS.

Uncheck the expansion option for a sector-for-sector restore;
the original partition size remains unchanged, with unallocated
space following it on larger disks.

SAFETY / LIMITS
- Destructive restores overwrite the selected drive. Use spare
  hardware first. Never select valuable data. The program explicitly
  refuses to RESTORE onto the active Windows and C: boot disks.
- Physical drive access requires BIOS INT 13h (EDD/LBA or CHS),
  512-byte sectors, physical volume locking, and Windows 98's
  Win16 compatibility bridge. CHS images use the BIOS-visible capacity,
  which may not be the entire physical drive. USB bridges and some
  controllers may not be exposed through the BIOS.
- The image file must be on a separate physical disk. A known matching
  volume always blocks the operation. Backup also blocks uncertain
  image destination mapping. Live system disk reads bypass source
  locking after explicit confirmation; secondary disk operations
  retain their lock checks. Ambiguous restores are always blocked.
- Single raw .IMG files, up to 4 GiB minus 512 bytes. The Windows
  edition does not restore split images from version 1.0.
- Expansion supports an MBR containing one primary FAT16 or FAT32
  partition only, and a larger target. No FAT12, GPT, extended
  partitions, NTFS, multiple partitions or disk-overlay loaders.
- FAT16 cluster size increases if required (maximum 32 KiB, approx
  2 GiB limit). Files, directories, attributes, LFN entries, boot
  record and MBR are preserved; sector addresses may change.
  The resize core rejects lost/crosslinked FAT16 allocations when
  reclustering and different mirrored FATs; run ScanDisk first.
- FAT32 retains cluster size and updates both FATs, boot/backup
  boot record and FSInfo where present. The new free area is not
  securely wiped. Expanded images are not sector-identical to the
  original raw image; writes are checked by reading them back.
- Cancellation/failure during restore leaves a partial target.
  Do not use it until a complete restore has succeeded.
- Raw read backup will not overwrite an existing image.

TEST STATUS
The actual FAT expansion core passed host-side synthetic FAT16
500 MiB -> 1000 MiB tests with both increased and unchanged cluster
size, and a FAT32 128 MiB -> 256 MiB test. The tests checked the MBR
size, BPB size, FAT mirrors, fragmented file contents, nested directory
contents and file attributes. Both native Windows binaries compiled
and executable structures were inspected. The complete Windows 98
BIOS/thunk/lock path HAS NOT BEEN TESTED on a Windows 98 installation.
This is a preview; verify on a spare CF card before relying on it.

SOURCE: included. Rebuild in Linux with Python 3, GCC and binutils.
Create a build directory; run python SOURCE/pebuild.py.
The original Win16 DLL is unchanged; to rebuild it use nebuild.py
with its original src/ directory layout.
Reference: Microsoft KB Q137176 (Win16 DPMI physical disk access);
KB Q195310 (Win9x pointer mapping); FAT BPB and FAT allocation rules.
