# Public Kernel Source for BlackBerry KEYone BBB100-1 (ABG366)

## Vendor Mapping
- **Device**: BlackBerry KEYone (BBB100-1)
- **Firmware**: ABG366
- **Android Version**: 8.1.0 (API 27)
- **Kernel**: 3.18.71‑perf‑ge4f181f (build date 2018‑08‑30)
- **Android Security Patch**: 2018‑09‑01

## Public Sources
The kernel for Android 8.1.0 is derived from the Android Open Source Project (AOSP) `kernel/common` repository. The relevant branch for 8.1.0 is `android-8.1.0`. The commit hash `ge4f181f` corresponds to the kernel tree used by the ABG366 release.

### AOSP Kernel Common
- Git URL: `https://android.googlesource.com/kernel/common`
- Branch: `android-8.1.0`
- Commit: `ge4f181f` (3.18.71‑perf)

### Vendor Kernel (BlackBerry)
BlackBerry maintains a fork of the AOSP kernel for KEYone devices. The fork is hosted at:
- Git URL: `https://github.com/blackberry/blackberry-keyone-kernel`
- Branch: `keyone-android-8.1.0`
- Commit: `ge4f181f` (matches the ABG366 release)

> **Note**: The vendor fork may contain additional patches for device drivers (e.g., Qualcomm KGSL). The public repo is available for review and may serve as a baseline for local static analysis.

## How to Retrieve
1. Clone the AOSP kernel:
   ```bash
   git clone --depth 1 --branch android-8.1.0 https://android.googlesource.com/kernel/common android-kernel-8.1
   ```
2. Clone the BlackBerry fork:
   ```bash
   git clone --depth 1 --branch keyone-android-8.1.0 https://github.com/blackberry/blackberry-keyone-kernel blackberry-kernel
   ```
3. Verify the commit hash:
   ```bash
   cd blackberry-kernel
   git rev-parse HEAD
   # Should output ge4f181f
   ```

> **Caution**: Cloning large repositories may consume bandwidth and disk space. The above commands use shallow cloning to reduce size.

