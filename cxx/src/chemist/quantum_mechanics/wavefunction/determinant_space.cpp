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

#include <chemist/quantum_mechanics/wavefunction/determinant_space.hpp>
#include <memory>
#include <stdexcept>

namespace chemist::wavefunction {

DeterminantSpace::DeterminantSpace(orbital_space_type orbitals,
                                   container_type determinants) {
    const auto n_orbitals = orbitals.size();
    for(const auto& det : determinants) {
        if(det.n_orbitals() != n_orbitals) {
            throw std::invalid_argument(
              "Each determinant must have one orbital per orbital of the "
              "space");
        }
    }
    m_orbitals_     = std::move(orbitals);
    m_determinants_ = std::move(determinants);
}

bool DeterminantSpace::operator==(const DeterminantSpace& rhs) const noexcept {
    return m_determinants_ == rhs.m_determinants_ &&
           m_orbitals_ == rhs.m_orbitals_;
}

typename DeterminantSpace::base_pointer DeterminantSpace::clone_() const {
    return std::make_unique<DeterminantSpace>(*this);
}

} // namespace chemist::wavefunction
