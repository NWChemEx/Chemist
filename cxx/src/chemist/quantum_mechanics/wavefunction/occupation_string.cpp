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

#include <chemist/quantum_mechanics/wavefunction/occupation_string.hpp>
#include <stdexcept>
#include <string>

namespace chemist::wavefunction {
namespace {

using size_type = OccupationString::size_type;

/// Throws std::out_of_range if @p orbital is not in [0, n_orbitals)
void assert_orbital(size_type orbital, size_type n_orbitals) {
    if(orbital < n_orbitals) return;
    throw std::out_of_range("Orbital " + std::to_string(orbital) +
                            " is not in the range [0, " +
                            std::to_string(n_orbitals) + ")");
}

/// Makes the occupation string with the orbitals in @p occupied set
auto make_string(size_type n_orbitals,
                 const OccupationString::index_vector& occupied) {
    OccupationString::bitset_type rv(n_orbitals);
    for(auto orbital : occupied) {
        assert_orbital(orbital, n_orbitals);
        if(rv.test(orbital)) {
            throw std::invalid_argument("Orbital " + std::to_string(orbital) +
                                        " is occupied more than once");
        }
        rv.set(orbital);
    }
    return rv;
}

} // namespace

OccupationString::OccupationString(size_type n_orbitals) :
  m_alpha_(n_orbitals), m_beta_(n_orbitals) {}

OccupationString::OccupationString(size_type n_orbitals,
                                   const index_vector& alpha,
                                   const index_vector& beta) :
  m_alpha_(make_string(n_orbitals, alpha)),
  m_beta_(make_string(n_orbitals, beta)) {}

bool OccupationString::is_occupied(Spin spin, size_type orbital) const {
    assert_orbital(orbital, n_orbitals());
    return occupations(spin).test(orbital);
}

typename OccupationString::index_vector OccupationString::occupied(
  Spin spin) const {
    const auto& bits = occupations(spin);
    index_vector rv;
    rv.reserve(bits.count());
    for(auto p = bits.find_first(); p != bitset_type::npos;
        p      = bits.find_next(p)) {
        rv.push_back(p);
    }
    return rv;
}

void OccupationString::excite(Spin spin, size_type from, size_type to) {
    assert_orbital(from, n_orbitals());
    assert_orbital(to, n_orbitals());
    auto& bits = occupations_(spin);
    if(!bits.test(from)) {
        throw std::invalid_argument("Trying to excite from an empty orbital");
    }
    if(bits.test(to)) {
        throw std::invalid_argument("Trying to excite into a filled orbital");
    }
    bits.reset(from);
    bits.set(to);
}

typename OccupationString::size_type OccupationString::excitation_level(
  const OccupationString& other) const {
    if(n_orbitals() != other.n_orbitals()) {
        throw std::invalid_argument(
          "OccupationStrings must have the same number of orbitals");
    }
    for(auto spin : {Spin::alpha, Spin::beta}) {
        if(n_electrons(spin) != other.n_electrons(spin)) {
            throw std::invalid_argument("OccupationStrings must have the same "
                                        "number of electrons of each "
                                        "spin");
        }
    }
    const auto n_alpha = (m_alpha_ ^ other.m_alpha_).count();
    const auto n_beta  = (m_beta_ ^ other.m_beta_).count();
    return (n_alpha + n_beta) / 2;
}

} // namespace chemist::wavefunction
