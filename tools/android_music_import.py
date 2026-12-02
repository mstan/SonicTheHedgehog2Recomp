"""Title hook for music conversion in the engine's Android import worker."""
from contextlib import redirect_stderr, redirect_stdout
from io import StringIO
import sys

def run(arguments):
    # The bridge and interpreter belong to the engine; these are title recipes.
    name = arguments[arguments.index('--campaign') + 1]
    modules = {'sound':'import_sound_donor', 'custom-smps':'import_custom_smps',
               'custom-vgm':'import_custom_vgm'}
    if name not in modules:
        return 'This music import is unavailable.'
    previous = sys.argv
    log = StringIO()
    try:
        sys.argv = [modules[name], *arguments]
        with redirect_stdout(log), redirect_stderr(log):
            result = __import__(modules[name]).main()
        if not result:
            return None
        return next((line.split(':', 1)[1] for line in reversed(log.getvalue().splitlines())
                     if line.startswith('S3K_CD_ERROR:')), 'The selected music could not be converted.')
    finally:
        sys.argv = previous
