# Device profile — BlackBerry KEYone BBB100-1

**Evidence:** Owner-provided terminal transcript of read-only ADB output, recorded on **2026-12-09**. Information was supplied in conversation; the repository agent did **not** independently access the phone. The locally saved raw report remains on the owner's machine under the Git-ignored `private/` directory and is not uploaded here.

**Additional evidence:** A direct read-only ADB interrogation of the owner's connected BBB100-1 was performed on **2026-12-15**. The device serial was used only for command targeting and is not recorded here. No ioctls, exploit code, fuzzing, or writes were performed.

## ADB-reported profile (sanitized)

| Field | Reported value |
| --- | --- |
| Model | `BBB100-1` |
| Device codename | `bbb100` |
| CPU ABI | `arm64-v8a` |
| Android build | `ABG366` |
| Build fingerprint | `blackberry/bbb100global/bbb100:8.1.0/OPM1.171019.026/ABG366:user/release-keys` |
| Android release / API level | `8.1.0` / `27` |
| Security patch level | `2018-09-01` |
| Kernel release | `3.18.71-perf-ge4f181f` |
| Kernel build time | `2018-08-30 01:21:17 EDT` |
| Kernel architecture | `aarch64` |
| SELinux | `Enforcing` |
| ADB shell identity | `uid=2000(shell)`, SELinux context `u:r:shell:s0` |
| `ro.boot.flash.locked` | `1` (reports locked) |
| `ro.boot.verifiedbootstate` | empty / **unknown**, not evidence of disabled verification |

**Privacy:** No USB device serial, IMEI, user account information, or raw unreviewed logs are included. The build fingerprint identifies a firmware build and is not a handset serial. Shell group memberships and vendor build-host names are omitted as unnecessary for this summary.

## Still unknown

- Exact matching public vendor kernel source tree, patch delta, and configuration.
- Whether the confirmed pre-fix KGSL code patterns are exploitable or mitigated by runtime behavior/vendor changes outside the recovered functions.
- Whether the relevant KGSL ioctls accept the required arguments and whether the mapped-VMA race or SVM range behavior has security impact on this build.
- Verified Boot state beyond the reported flash-lock property.
- Reproducible, authorized proof of any temporary root escalation.

**Important:** Android release and kernel version alone do not establish vulnerability. Published BBB100-2 / BBB100-3 results use different builds and must not be treated as verified on ABG366.

## Direct read-only ADB observations — 2026-12-15

The connected device independently reported the same target identity: `BBB100-1`, `bbb100`, `ABG366`, Android `8.1.0` / API `27`, kernel `3.18.71-perf-ge4f181f` built **2018-08-30**, security patch `2018-09-01`, and SELinux `Enforcing`. `ro.boot.flash.locked` reported `1`; verified-boot state properties were blank and remain unknown.

The KGSL device is present at runtime:

- `/dev/kgsl-3d0` exists as a character device with mode `0666`, owner/group `system:system`, SELinux context `u:object_r:gpu_device:s0`, and major/minor `239,0`.
- `/proc/devices` reports major `239` as `kgsl`.
- `/sys/class/kgsl/kgsl-3d0` exists and links to the Qualcomm KGSL platform device.
- The resolved platform path is `/sys/devices/soc/1c00000.qcom,kgsl-3d0/kgsl/kgsl-3d0`; the `shell` domain received `Permission denied` when reading the exposed `gpu_model`, clock, `dev`, and timestamp attributes.
- `/dev/kgsl` and `/dev/dri/card0` were absent in the same shell listing. The KGSL target node is specifically `/dev/kgsl-3d0`.
- Shell-domain `access(2)` checks returned success for read and write access to `/dev/kgsl-3d0` and failure for execute access; the node itself was not opened.
- Reading `/sys/class/kgsl/kgsl-3d0/dev` as the `shell` domain returned `Permission denied`; this does not affect the observed device-node metadata.

These observations establish runtime node exposure and its mode/context, but not memory-management ioctl argument acceptance, race behavior, memory corruption, privilege escalation, or temporary root.

## Authorized controlled KGSL probe — 2026-12-15

After explicit authorization, a self-written temporary static AArch64 helper was pushed to `/data/local/tmp`, run once as the ADB `shell` domain, and removed. It performed only `open(O_RDONLY)` on `/dev/kgsl-3d0`, `IOCTL_KGSL_DEVICE_GETPROPERTY` (`0xc0180902`), and `close`; it did not allocate/map memory or issue a memory-management ioctl.

Observed result: `open_rc=0`, `ioctl_rc=0`, `close_rc=0`. The returned property structure contained `device_id=1`, `chip_id=0x05000600`, `mmu_enabled=256`, `gpu_id=0`, `gmem_base=0x0`, and `gmem_size=139264`. These raw fields are recorded as driver output; no hardware interpretation is asserted from them. Device-side cleanup was verified with `test ! -e`.

This proves that the `shell` domain can open the target node and receive a benign KGSL property response. It does not prove that an ordinary app can do the same, that `MAP_USER_MEM` accepts a request, or that any vulnerability, race, privilege escalation, or temporary root exists.

## Authorized single valid `MAP_USER_MEM` probe — 2026-12-15

After the benign property probe, an explicitly authorized helper made one valid address/SVM request using a single 4096-byte anonymous page, zero offset, page-aligned size, and the CPU-map flag. It then called `SHAREDMEM_FREE`, `munmap`, and `close` once. No malformed values, repetition, concurrency, or race was used.

Observed result: `map_rc=0`, returned `gpuaddr=0x4cfe621000`, `free_rc=-1` with `errno=22 (EINVAL)`, `munmap_rc=0`, and `close_rc=0`. The helper process exited; its temporary file and process were verified absent afterward, and the device remained `Enforcing` with `/dev/kgsl-3d0` present. The explicit free failure is recorded as an unresolved cleanup behavior; no alternative cleanup ioctl was attempted.

This proves acceptance of one valid `MAP_USER_MEM` request from the ADB shell domain and materially strengthens runtime reachability of the address/SVM route. It does not prove a vulnerable range condition, memory corruption, race, privilege escalation, or temporary root.

## Authorized ordinary-application KGSL probe — 2026-12-15

A disposable minimally signed APK ran the driver operation in its own process, without root permissions, privileged signature, system-app status, `run-as`, SELinux changes, helper process, retries, loops, malformed values, or alternative cleanup. The process reported UID `10197` and SELinux domain `u:r:untrusted_app:s0:c512,c768`.

The app opened `/dev/kgsl-3d0` successfully and completed one valid page-sized address/SVM `MAP_USER_MEM` request. Its sanitized result was `open_rc=42`, `map_rc=0`, `gpuaddr_present=true`, `munmap_rc=0`, and `close_rc=0`; it did not issue `SHAREDMEM_FREE`. The package and process were absent after uninstall. The device remained SELinux `Enforcing`, with `/dev/kgsl-3d0` present and labeled `gpu_device` with mode `0666`.

This establishes application reachability for one valid map under the observed conditions. It does not establish a vulnerable range condition, VMA race, memory corruption, privilege escalation, or temporary root.

## Authorized ordinary-application range-gate probe — 2026-12-15

In a fresh disposable app process, the valid map was followed by one KGSL file `mmap` using the returned `gpuaddr` as the page offset. The operation returned `-1` with `errno=22 (EINVAL)`, as predicted by the exact range gate; no device VMA was created. Ordinary anonymous-page `munmap` and file `close` succeeded, and package/process cleanup was verified. The device remained `Enforcing` with `/dev/kgsl-3d0` present and unchanged.

## Read-only inspection when needed

Connect and authorize **only the owner's** device. These commands query properties without changing it:

```sh
adb devices -l
adb shell getprop ro.product.model
adb shell getprop ro.build.display.id
adb shell getprop ro.build.version.release
adb shell getprop ro.build.version.security_patch
adb shell getprop ro.build.fingerprint
adb shell uname -a
adb shell getenforce
adb shell getprop ro.boot.verifiedbootstate
adb shell getprop ro.boot.flash.locked
adb shell id
```

Some properties may be blank or unavailable. A blank result must remain unknown.

**Privacy:** `adb devices -l` may reveal a serial number. Do not commit serial numbers, IMEI, phone number, unique IDs, user data, or the raw unreviewed terminal capture. Summarize non-identifying observations and record the inspection date.

No commands above execute exploits, elevate privileges, or write partitions.

## GOAL 009 controlled allocation/VMA attempt — 2026-12-15

The exact target passed the preflight identity, SELinux, KGSL-node, boot-complete, and ADB-health checks. A disposable ordinary application in `u:r:untrusted_app_25:s0:c512,c768` (UID `10199`) opened the node and issued exactly one documented `IOCTL_KGSL_GPUMEM_ALLOC_ID` request for 4096 bytes. Allocation succeeded with sanitized result `id=1`, `gpuaddr=0x300000`, and `mmapsize=4096`; this address is inside the reconstructed compatible interval. The application made exactly one file-backed writable `mmap` attempt using the returned ID offset, and it returned `EACCES` (`errno=13`). It then freed the allocation by ID and closed the descriptor successfully. No device VMA was created, so no VMA callback or teardown was exercised.

The diagnostic used a read-only device descriptor while requesting a writable mapping; therefore this single `EACCES` is consistent with a generic file-permission boundary and does not establish driver `mmap` reachability. The app was removed, package/process absence was verified, SELinux remained `Enforcing`, the node remained present, and no reboot, hang, warning, ANR, or persistent change was observed. No retry is authorized by GOAL 009. Temporary root remains unverified.

## Comparison rule

Only compare a candidate vulnerability to this BBB100-1 after gathering the **actual** profile; matching the Android major version alone is insufficient.
