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

#pragma once
#include <chemist/quantum_mechanics/wavefunction/mos.hpp>
#include <chemist/quantum_mechanics/wavefunction/occupation_string.hpp>
#include <chemist/quantum_mechanics/wavefunction/vector_space.hpp>
#include <vector>

namespace chemist::wavefunction {

/** @brief The space spanned by a set of determinants.
 *
 *  A DeterminantSpace is the many-electron basis of a CI calculation. It holds
 *  the determinants spanning the space, in a fixed order, and the orbitals the
 *  determinants are built from. The order of the determinants is the order of
 *  the rows and columns of the tensor representation of an operator in the
 *  space, *e.g.*, of the CI Hamiltonian.
 *
 *  DeterminantSpace derives from VectorSpace so that it
 *  can be the bra or ket of a chemist::braket::BraKet, *i.e.*, so that the CI
 *  Hamiltonian is the tensor representation of the electronic Hamiltonian in
 *  a DeterminantSpace.
 */
class DeterminantSpace : public VectorSpace {
private:
    /// Type *this derives from
    using base_type = VectorSpace;

public:
    /// Type of the orbitals the determinants are built from
    using orbital_space_type = MOs;

    /// Type of a read-only reference to the orbitals
    using const_orbital_space_reference = const orbital_space_type&;

    /// Type of the determinants spanning the space
    using determinant_type = OccupationString;

    /// Type of a read-only reference to a determinant
    using const_reference = const determinant_type&;

    /// Type of the container holding the determinants
    using container_type = std::vector<determinant_type>;

    /// Type of an iterator over the determinants
    using const_iterator = typename container_type::const_iterator;

    /// Pull in the base class's types
    using typename base_type::base_pointer;
    using typename base_type::size_type;

    /** @brief Creates an empty space.
     *
     *  The default space has no orbitals and no determinants.
     *
     *  @throw None No throw guarantee.
     */
    DeterminantSpace() = default;

    /** @brief Creates the space spanned by @p determinants.
     *
     *  @param[in] orbitals The orbitals the determinants are built from.
     *  @param[in] determinants The determinants spanning the space, in the
     *                          order they are to be indexed.
     *
     *  @throw std::invalid_argument if the number of orbitals of a
     *                               determinant in @p determinants differs
     *                               from the number of orbitals in
     *                               @p orbitals. Strong throw guarantee.
     */
    DeterminantSpace(orbital_space_type orbitals, container_type determinants);

    /// Defaulted copy ctor, as the base class's is protected
    DeterminantSpace(const DeterminantSpace& other) = default;

    /// Defaulted move ctor, as the base class's is protected
    DeterminantSpace(DeterminantSpace&& other) noexcept = default;

    /// Defaulted copy assignment, as the base class's is protected
    DeterminantSpace& operator=(const DeterminantSpace& rhs) = default;

    /// Defaulted move assignment, as the base class's is protected
    DeterminantSpace& operator=(DeterminantSpace&& rhs) noexcept = default;

    /** @brief The orbitals the determinants are built from.
     *
     *  @return The orbitals, by read-only reference.
     *
     *  @throw None No throw guarantee.
     */
    const_orbital_space_reference orbitals() const noexcept {
        return m_orbitals_;
    }

    /** @brief The @p i-th determinant of the space.
     *
     *  @param[in] i The index of the requested determinant. Must be in the
     *               range [0, size()).
     *
     *  @return The @p i-th determinant, by read-only reference.
     *
     *  @throw std::out_of_range if @p i is not in the range [0, size()).
     *                           Strong throw guarantee.
     */
    const_reference at(size_type i) const { return m_determinants_.at(i); }

    /// An iterator to the first determinant. No throw guarantee.
    const_iterator begin() const noexcept { return m_determinants_.begin(); }

    /// An iterator just past the last determinant. No throw guarantee.
    const_iterator end() const noexcept { return m_determinants_.end(); }

    /** @brief Is *this value equal to @p rhs?
     *
     *  Two spaces are value equal if their orbitals are value equal and they
     *  have the same determinants in the same order.
     *
     *  @param[in] rhs The space to compare against.
     *
     *  @return True if *this is value equal to @p rhs and false otherwise.
     *
     *  @throw None No throw guarantee.
     */
    bool operator==(const DeterminantSpace& rhs) const noexcept;

    /** @brief Is *this different from @p rhs?
     *
     *  @param[in] rhs The space to compare against.
     *
     *  @return False if *this is value equal to @p rhs and true otherwise.
     *
     *  @throw None No throw guarantee.
     */
    bool operator!=(const DeterminantSpace& rhs) const noexcept {
        return !(*this == rhs);
    }

protected:
    /// Implements clone by calling the copy ctor
    base_pointer clone_() const override;

    /// Implements size by returning the number of determinants
    size_type size_() const noexcept override { return m_determinants_.size(); }

    /// Implements are_equal by calling operator==
    bool are_equal_(const base_type& rhs) const noexcept override {
        return are_equal_impl_<DeterminantSpace>(rhs);
    }

private:
    /// The orbitals the determinants are built from
    orbital_space_type m_orbitals_;

    /// The determinants spanning the space
    container_type m_determinants_;
};

} // namespace chemist::wavefunction
