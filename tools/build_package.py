"""Build the Uelectronics ESP32 Arduino platform from an official arduino-esp32 release.

Usage:
    python build_package.py <upstream core dir> <patches dir> <output dir> <version>

<upstream core dir> is the extracted esp32-core-X.Y.Z.zip from Espressif.
The output dir gets one folder, Uelectronics-esp32-<version>/, ready to zip.

What changes versus upstream:
- boards.txt keeps the generic Dev Modules listed in GENERIC and adds the UNIT
  boards in UNIT_BOARDS, each generated from the upstream block of its chip so
  the menus always match the core version.
- variants/ keeps only the folders those boards use, plus patches/variants/.
- platform.txt is renamed to "ESP32 Uelectronics" with the package version.
"""
import os
import re
import shutil
import sys

# Generic Dev Modules shipped in the package (upstream ids, in menu order)
GENERIC = ["esp32_family", "esp32", "esp32s2", "esp32s3", "esp32c3", "esp32c5", "esp32c6", "esp32h2", "esp32p4"]

C6_4MB_DROP = re.compile(r"(8MB|16MB|_2MB$|^fatflash$)")

UNIT_BOARDS = [
    # (board id, upstream parent, overrides, menu option that must be first, option filter)
    ("DualMCU_ESP32", "esp32", {
        "name": "UNIT DualMCU ESP32",
        "build.variant": "DualMCU_ESP32",
        "build.board": "UNIT_DUALMCU_ESP32",
    }, {}, None),
    ("DualMCU-ONE_ESP32", "esp32", {
        "name": "UNIT DualMCU-ONE ESP32",
        "build.variant": "DualMCU-ONE_ESP32",
        "build.board": "UNIT_DUALMCU_ONE_ESP32",
    }, {}, None),
    ("pulsar_esp32c5", "esp32c5", {
        "name": "PULSAR ESP32-C5 SENSE",
        "build.variant": "pulsar_esp32c5",
        "build.board": "PULSAR_ESP32C5",
        "build.flash_size": "8MB",
        "build.partitions": "default_8MB",
        "build.cdc_on_boot": "1",
        "build.defines": "-DBOARD_HAS_PSRAM",
        "upload.maximum_size": "3342336",
    }, {"FlashSize": "8M", "PSRAM": "enabled", "CDCOnBoot": "cdc", "PartitionScheme": "default_8MB"}, None),
    ("pulsar_esp32c6", "esp32c6", {
        "name": "PULSAR ESP32-C6",
        "build.variant": "pulsar_esp32c6",
        "build.board": "PULSAR_ESP32C6",
    }, {}, lambda menu, opt: not (
        (menu == "FlashSize" and opt != "4M") or (menu == "PartitionScheme" and C6_4MB_DROP.search(opt)))),
    ("pulsar_esp32h2", "esp32h2", {
        "name": "PULSAR ESP32H2",
        "build.variant": "pulsar_esp32h2",
        "build.board": "PULSAR_ESP32H2",
    }, {}, None),
    ("touch-dot_esp32_s3", "esp32s3", {
        "name": "Touch Dot ESP32-S3",
        "build.variant": "touch-dot_esp32_s3",
        "build.board": "touch_dot_esp32s3",
    }, {}, None),
]


def read_boards(path):
    """Return (header lines, {board id: [(key, value), ...]}) keeping file order."""
    header, blocks, seen_board = [], {}, False
    for raw in open(path, encoding="utf-8"):
        line = raw.rstrip("\r\n")
        if "=" in line and not line.startswith("#"):
            key, value = line.split("=", 1)
            if not key.startswith("menu."):
                seen_board = True
                bid, _, rest = key.partition(".")
                blocks.setdefault(bid, []).append((rest, value))
                continue
        if not seen_board:
            header.append(line)
    return header, blocks


def make_unit_block(bid, parent_lines, overrides, default_first, keep):
    base, menus, order = [], {}, []
    for key, value in parent_lines:
        value = overrides.get(key, value)
        if key.startswith("menu."):
            _, menu, opt = key.split(".")[:3]
            if keep and not keep(menu, opt):
                continue
            if menu not in menus:
                menus[menu] = {}
                order.append(menu)
            menus[menu].setdefault(opt, []).append(f"{bid}.{key}={value}")
        else:
            base.append(f"{bid}.{key}={value}")
    missing = set(overrides) - {k for k, _ in parent_lines}
    if missing:
        sys.exit(f"{bid}: override keys not in upstream {sorted(missing)}")
    out = ["", "##############################################################", f"# {overrides['name']}", ""] + base + [""]
    for menu in order:
        opts = menus[menu]
        first = default_first.get(menu)
        if first is not None and first not in opts:
            sys.exit(f"{bid}: menu {menu} has no option {first}")
        for opt in ([first] if first else []) + [o for o in opts if o != first]:
            out.extend(opts[opt])
        out.append("")
    return out


def main(upstream, patches, outdir, version):
    dst = os.path.join(outdir, f"Uelectronics-esp32-{version}")
    if os.path.exists(dst):
        sys.exit(f"{dst} already exists")
    shutil.copytree(upstream, dst, ignore=shutil.ignore_patterns("variants", "boards.txt"))

    header, blocks = read_boards(os.path.join(upstream, "boards.txt"))
    out = header[:]
    variants = set()
    for bid in GENERIC:
        out += ["", "##############################################################"]
        for key, value in blocks[bid]:
            out.append(f"{bid}.{key}={value}")
            if key == "build.variant":
                variants.add(value)
    for bid, parent, overrides, default_first, keep in UNIT_BOARDS:
        out += make_unit_block(bid, blocks[parent], overrides, default_first, keep)
    open(os.path.join(dst, "boards.txt"), "w", encoding="utf-8", newline="\n").write("\n".join(out) + "\n")

    for v in sorted(variants):
        shutil.copytree(os.path.join(upstream, "variants", v), os.path.join(dst, "variants", v))
    for v in sorted(os.listdir(os.path.join(patches, "variants"))):
        shutil.copytree(os.path.join(patches, "variants", v), os.path.join(dst, "variants", v))

    pt = os.path.join(dst, "platform.txt")
    text = open(pt, encoding="utf-8").read()
    text = re.sub(r"(?m)^name=.*$", "name=ESP32 Uelectronics", text, count=1)
    text = re.sub(r"(?m)^version=.*$", f"version={version}", text, count=1)
    open(pt, "w", encoding="utf-8", newline="\n").write(text)

    print(f"{dst}\n  boards: {', '.join(GENERIC[1:] + [b[0] for b in UNIT_BOARDS])}\n  variants: {len(os.listdir(os.path.join(dst, 'variants')))}")


if __name__ == "__main__":
    main(*sys.argv[1:5])
