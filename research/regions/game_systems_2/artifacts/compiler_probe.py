"""Check two research candidates with the selected compiler, without promotion."""
import hashlib
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path.cwd()))
from tools.compiler_config import prodg_flags, game_c_compiler
from tools.relink import (apply_compiled_relocations, compile_prodg_function,
                         read_asm_function_bytes, read_asm_text_base,
                         read_elf_section_data, read_function_metadata, read_symbol_addresses)

folder = Path("research/regions/game_systems_2/artifacts")
asm = Path("build/GVJE08/asm/unknown/game_systems_2.s")
metadata = read_function_metadata(asm)
results = []
version = game_c_compiler()["version"]
for name, source in [("fn_8011C894", "entity_lookup_probe.c"),
                     ("fn_8011FD08", "aux_effects_probe.c")]:
    output = Path("build/GVJE08/research/game_systems_2") / f"{name}.o"
    compile_prodg_function(Path("build/native-tools/wibo"), Path("build/tools/compilers"),
                          folder / source, name, version, output)
    actual = bytearray(read_elf_section_data(output, ".text"))
    function = metadata[name]
    apply_compiled_relocations(output, actual,
                              read_symbol_addresses(Path("config/GVJE08/symbols.txt")),
                              base_address=read_asm_text_base(asm) + function["offset"],
                              original_object=Path("build/GVJE08/obj/unknown/game_systems_2.o"),
                              original_offset=function["offset"], original_size=function["size"])
    expected = read_asm_function_bytes(asm, name)
    (folder / f"{name}.expected.bin").write_bytes(expected)
    (folder / f"{name}.actual.bin").write_bytes(actual)
    results.append(dict(function=name, version=version, flags=prodg_flags(),
                        source=source, source_sha256=hashlib.sha256((folder / source).read_bytes()).hexdigest(),
                        expected_size=len(expected), actual_size=len(actual),
                        exact_match=bytes(actual) == expected,
                        differing_offsets=[i for i in range(max(len(expected), len(actual)))
                                           if expected[i:i+1] != actual[i:i+1]]))
(folder / "compiler-probes.json").write_text(json.dumps(results, indent=2) + "\n")
print(json.dumps(results, indent=2))
