"""The library of all production objects, for tests that link a few of them.

A test names the objects it checks. What these refer to in turn comes from the
library written by build_msvc.py, so that no list has to follow the sources.
"""
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parent.parent


def add_argument(parser):
    parser.add_argument('--library', type=Path, help='openmfc_objects.lib from build_msvc.py')


def select(args, sources, checked):
    """The sources to compile: with the library, the test and the objects that it inspects."""
    if not args.library:
        return sources
    return [source for source in sources if source.startswith('tests/') or source in checked]


def link_arguments(args):
    if not args.library:
        return []
    sys.path.insert(0, str(ROOT / 'phase4/scripts'))
    import build_msvc
    # A test may bring its own version of a function. Its objects come first,
    # so with /FORCE:MULTIPLE that version wins.
    return ['/FORCE:MULTIPLE', '/INCLUDE:openmfc_virtual_bindings', str(args.library.resolve())] + [name + '.lib' for name in build_msvc.SYSTEM_LIBRARIES]
