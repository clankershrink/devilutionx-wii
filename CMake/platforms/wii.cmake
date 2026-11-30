#General compilation options
set(ASAN OFF)
set(UBSAN OFF)
set(BUILD_TESTING OFF)
# Packed MPQs (DIABDAT.MPQ / hellfire*.mpq). Official upstream Wii uses
# UNPACKED_MPQS ON for RAM, but unpacking to thousands of files makes SD
# loads very slow on real hardware. Match our old fork: packed archives.
set(UNPACKED_MPQS OFF)
# Same 32 KiB libmpq read buffer as the old Wii fork (RAM-conscious).
set(LIBMPQ_FILE_BUFFER_SIZE 32768)
set(DEVILUTIONX_SYSTEM_LIBSODIUM OFF)
set(DEVILUTIONX_SYSTEM_SDL_IMAGE OFF)
set(DEVILUTIONX_STATIC_LIBSODIUM ON)
set(DEVILUTIONX_SYSTEM_BZIP2 OFF)
set(DISABLE_ZERO_TIER ON)
set(PREFILL_PLAYER_NAME ON)
set(DEVILUTIONX_GAMEPAD_TYPE Nintendo)
set(NONET ON)

# The 3ds build handles the stripping in a custom way.
set(DEVILUTIONX_DISABLE_STRIP ON)

