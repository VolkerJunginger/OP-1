from pathlib import Path
import subprocess
import sys
import tempfile
from zipfile import ZipFile

source = Path(__file__).resolve().parents[1]
plugins = [source / name / 'plugin' for name in ('Delayed', 'Pitch-Delay', 'Bubbler')]
exports = [
    ('delay_dsp.c', 'dl_init dl_set_smooth dl_render dl_render_at dl_time dl_freq dl_rate_milli dl_wave'),
    ('pitch_dsp.c', 'pd_init pd_render pd_render_at pd_pitch_index pd_time pd_cents pd_pitch_label pd_rate'),
]
if len(sys.argv) != 2:
    raise SystemExit('Usage: python3 compare_optimization.py PREVIOUS_TESTBUILD.zip')

with tempfile.TemporaryDirectory() as tmp, ZipFile(sys.argv[1]) as baseline:
    root = Path(tmp)
    for profile in (False, True):
        base = ['clang', '-std=c99', '-Wall', '-Wextra', '-Werror']
        base += ['-O3'] if profile else ['-O1', '-fsanitize=address,undefined', '-fno-sanitize-recover=all']
        objects = []
        for plugin, (name, symbols) in zip(plugins, exports):
            old = root / name
            old.write_bytes(baseline.read(f'Source/{plugin.parent.name}/plugin/{name}'))
            obj = root / f'{name}.o'
            aliases = [f'-D{symbol}=baseline_{symbol}' for symbol in symbols.split()]
            subprocess.run(base + aliases + ['-I', str(plugin), '-c', str(old), '-o', str(obj)], check=True)
            objects.append(str(obj))
        exe = root / 'compare'
        includes = [flag for plugin in plugins for flag in ('-I', str(plugin))]
        dsp = [plugins[0]/'delay_dsp.c', plugins[1]/'pitch_dsp.c',
               plugins[2]/'bubbler_dsp.c', plugins[2]/'bubbler_params.c']
        subprocess.run(base + includes + [str(Path(__file__).with_name('test_optimization.c'))] +
                       [str(path) for path in dsp] + objects + ['-o', str(exe)], check=True)
        subprocess.run([str(exe)] + (['profile'] if profile else []), check=True)
