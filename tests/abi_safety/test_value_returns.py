#!/usr/bin/env python3
"""Exported member functions that return an object by value.

The Microsoft x64 ABI passes the storage for such a result after the object of
a member function and expects its address as the return value. The exported
bodies are plain functions, so both must be written out: the object comes first,
the storage second, and the function returns the storage.
"""
import json
from pathlib import Path
import re
import sys
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
from gen_weak_stubs import generate_stub_name

BY_VALUE = re.compile(r'@@[A-Z]E[AB]A\?A[VUT]')
STORAGE = re.compile(r'(?i)^(p?ret|_*ret|p?result|storage|output)$')


class ValueReturns(unittest.TestCase):
    def test_parameter_order_and_result(self):
        entries = json.loads((ROOT / 'mfc_complete_ordinal_mapping.json').read_text())['exports']['mfc140u']
        wanted = {generate_stub_name(entry['symbol']): entry['symbol'] for entry in entries
                  if BY_VALUE.search(entry['symbol'])}
        definition = re.compile(r'^extern "C"\s+([^;{}()]*?)\b(impl__\w+)\s*\(([^;{}]*?)\)\s*\{', re.M | re.S)
        checked, problems = 0, []
        for source in (ROOT / 'phase4/src').rglob('*.cpp'):
            for match in definition.finditer(source.read_text(errors='replace')):
                if match[2] not in wanted:
                    continue
                checked += 1
                result = re.sub(r'\b(MS_ABI|AFXAPI)\b', '', match[1]).strip()
                first = re.sub(r'/\*.*?\*/', '', match[3].split(',')[0]).strip()
                name = re.search(r'(\w+)$', first)
                if not result.endswith('*') or (name and STORAGE.match(name[1])):
                    problems.append(f'{source.relative_to(ROOT)}: {wanted[match[2]]}')
        self.assertGreater(checked, 200)
        self.assertEqual(problems, [])


if __name__ == '__main__':
    unittest.main()
