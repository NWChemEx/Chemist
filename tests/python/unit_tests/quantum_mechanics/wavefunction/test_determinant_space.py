# Copyright 2026 NWChemEx-Project
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

import unittest

from chemist.wavefunction import (
    DeterminantSpace,
    MOs,
    OccupationString,
    VectorSpace,
)

from ..test_qm import h2_mos


def two_orbital_cisd_strings():
    return [
        OccupationString(2, [0], [0]),
        OccupationString(2, [1], [0]),
        OccupationString(2, [0], [1]),
        OccupationString(2, [1], [1]),
    ]


class TestDeterminantSpace(unittest.TestCase):
    def setUp(self):
        self.mos = h2_mos()
        self.strings = two_orbital_cisd_strings()
        self.defaulted = DeterminantSpace()
        self.space = DeterminantSpace(self.mos, self.strings)

    def test_default_ctor(self):
        self.assertEqual(len(self.defaulted), 0)
        self.assertEqual(self.defaulted.orbitals, MOs())

    def test_value_ctor(self):
        self.assertEqual(len(self.space), 4)
        self.assertEqual(self.space.orbitals, self.mos)
        for i, string in enumerate(self.strings):
            self.assertEqual(self.space.at(i), string)

    def test_value_ctor_throws(self):
        wrong = self.strings + [OccupationString(3, [0], [0])]
        with self.assertRaises(ValueError):
            DeterminantSpace(self.mos, wrong)

    def test_at_throws(self):
        with self.assertRaises(IndexError):
            self.space.at(4)

    def test_iteration(self):
        self.assertEqual(list(self.space), self.strings)
        self.assertEqual(list(self.defaulted), [])

    def test_is_a_vector_space(self):
        self.assertIsInstance(self.space, VectorSpace)
        self.assertEqual(self.space.size(), 4)

    def test_comparisons(self):
        self.assertEqual(self.space, DeterminantSpace(self.mos, self.strings))
        self.assertNotEqual(self.space, self.defaulted)
        reordered = [self.strings[i] for i in (0, 2, 1, 3)]
        self.assertNotEqual(self.space, DeterminantSpace(self.mos, reordered))
