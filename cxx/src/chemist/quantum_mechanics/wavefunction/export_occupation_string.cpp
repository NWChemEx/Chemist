/*
 * Copyright 2026 NWChemEx-Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "export_wavefunction.hpp"
#include <chemist/quantum_mechanics/wavefunction/occupation_string.hpp>
#include <vector>

namespace chemist::wavefunction {

void export_occupation_string(python_module_reference m) {
    using size_type    = typename OccupationString::size_type;
    using index_vector = typename OccupationString::index_vector;

    // N.B. boost::dynamic_bitset has no Python counterpart, so the occupation
    // string of a spin is returned as a list of bools, one per orbital.
    auto occupations = [](const OccupationString& self, Spin spin) {
        const auto& bits = self.occupations(spin);
        std::vector<bool> rv(bits.size());
        for(size_type p = 0; p < bits.size(); ++p) rv[p] = bits.test(p);
        return rv;
    };

    python_class_type<OccupationString>(m, "OccupationString")
      .def(py::init<>())
      .def(py::init<size_type>())
      .def(py::init<size_type, const index_vector&, const index_vector&>())
      .def("n_orbitals", &OccupationString::n_orbitals)
      .def("n_electrons", &OccupationString::n_electrons)
      .def("is_occupied", &OccupationString::is_occupied)
      .def("occupied", &OccupationString::occupied)
      .def("occupations", occupations)
      .def("excite", &OccupationString::excite)
      .def("excitation_level", &OccupationString::excitation_level)
      .def(py::self == py::self)
      .def(py::self != py::self);
}

} // namespace chemist::wavefunction
