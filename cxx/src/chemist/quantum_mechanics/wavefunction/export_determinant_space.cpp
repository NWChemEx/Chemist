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
#include <chemist/quantum_mechanics/wavefunction/determinant_space.hpp>

namespace chemist::wavefunction {

void export_determinant_space(python_module_reference m) {
    using orbital_space_type = typename DeterminantSpace::orbital_space_type;
    using container_type     = typename DeterminantSpace::container_type;
    using size_type          = typename DeterminantSpace::size_type;

    auto get_orbitals = [](const DeterminantSpace& self) {
        return self.orbitals();
    };
    auto at = [](const DeterminantSpace& self, size_type i) {
        return self.at(i);
    };
    auto iter = [](const DeterminantSpace& self) {
        return py::make_iterator(self.begin(), self.end());
    };

    python_class_type<DeterminantSpace, VectorSpace>(m, "DeterminantSpace")
      .def(py::init<>())
      .def(py::init<orbital_space_type, container_type>())
      .def_property_readonly("orbitals", get_orbitals)
      .def("at", at)
      .def("__len__", &DeterminantSpace::size)
      .def("__iter__", iter, py::keep_alive<0, 1>())
      .def(py::self == py::self)
      .def(py::self != py::self);
}

} // namespace chemist::wavefunction
