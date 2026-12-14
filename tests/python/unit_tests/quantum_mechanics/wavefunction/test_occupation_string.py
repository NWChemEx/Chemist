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

from chemist import Spin
from chemist.wavefunction import OccupationString


class TestOccupationString(unittest.TestCase):
    def setUp(self):
        self.defaulted = OccupationString()
        self.empty = OccupationString(4)
        self.det = OccupationString(4, [0, 2], [1])

    def test_default_ctor(self):
        self.assertEqual(self.defaulted.n_orbitals(), 0)
        self.assertEqual(self.defaulted.n_electrons(Spin.alpha), 0)
        self.assertEqual(self.defaulted.n_electrons(Spin.beta), 0)

    def test_n_orbitals_ctor(self):
        self.assertEqual(self.empty.n_orbitals(), 4)
        self.assertEqual(self.empty.n_electrons(Spin.alpha), 0)
        self.assertEqual(self.empty.n_electrons(Spin.beta), 0)

    def test_value_ctor(self):
        self.assertEqual(self.det.n_orbitals(), 4)
        self.assertEqual(self.det.occupied(Spin.alpha), [0, 2])
        self.assertEqual(self.det.occupied(Spin.beta), [1])

    def test_value_ctor_throws(self):
        with self.assertRaises(IndexError):
            OccupationString(4, [4], [])
        with self.assertRaises(ValueError):
            OccupationString(4, [1, 1], [])

    def test_n_electrons(self):
        self.assertEqual(self.det.n_electrons(Spin.alpha), 2)
        self.assertEqual(self.det.n_electrons(Spin.beta), 1)

    def test_is_occupied(self):
        self.assertTrue(self.det.is_occupied(Spin.alpha, 0))
        self.assertFalse(self.det.is_occupied(Spin.alpha, 1))
        self.assertTrue(self.det.is_occupied(Spin.beta, 1))
        with self.assertRaises(IndexError):
            self.det.is_occupied(Spin.alpha, 4)

    def test_occupations(self):
        alpha = [True, False, True, False]
        self.assertEqual(self.det.occupations(Spin.alpha), alpha)
        beta = [False, True, False, False]
        self.assertEqual(self.det.occupations(Spin.beta), beta)

    def test_excite(self):
        self.det.excite(Spin.alpha, 2, 3)
        self.assertEqual(self.det, OccupationString(4, [0, 3], [1]))
        with self.assertRaises(ValueError):
            self.det.excite(Spin.alpha, 1, 2)

    def test_excitation_level(self):
        self.assertEqual(self.det.excitation_level(self.det), 0)
        other = OccupationString(4, [0, 3], [2])
        self.assertEqual(self.det.excitation_level(other), 2)

    def test_comparisons(self):
        self.assertEqual(self.det, OccupationString(4, [0, 2], [1]))
        self.assertNotEqual(self.det, OccupationString(4, [0, 2], [2]))
        self.assertEqual(self.defaulted, OccupationString(0))
