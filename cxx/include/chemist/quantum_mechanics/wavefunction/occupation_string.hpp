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
#include <boost/dynamic_bitset.hpp>
#include <chemist/enums.hpp>
#include <cstddef>
#include <vector>

namespace chemist::wavefunction {

/** @brief A Slater determinant in the occupation number representation.
 *
 *  An OccupationString records which spin orbitals of a set of spatial
 *  orbitals are occupied. Each spin has its own string of occupation bits,
 *  such that bit @f$p@f$ of the @f$\alpha@f$ (@f$\beta@f$) string is set when
 *  the @f$\alpha@f$ (@f$\beta@f$) spin orbital of spatial orbital @f$p@f$ is
 *  occupied.
 *
 *  The phase of a determinant is defined by ordering its spin orbitals with
 *  all of the @f$\alpha@f$ spin orbitals first, followed by all of the
 *  @f$\beta@f$ spin orbitals, and, within each spin, in ascending order of the
 *  spatial orbitals.
 *
 *  OccupationString is a value type. Unlike Determinant, it is not a
 *  Wavefunction: it knows nothing about the spatial orbitals themselves, only
 *  how many of them there are. It is meant to be the basis of a many-electron
 *  space, e.g., a DeterminantSpace, which holds the orbitals.
 */
class OccupationString {
public:
    /// Type used for indexing and counting
    using size_type = std::size_t;

    /// Type of a list of orbital indices
    using index_vector = std::vector<size_type>;

    /// Type of the occupation string of one spin
    using bitset_type = boost::dynamic_bitset<>;

    /** @brief Creates a determinant with no orbitals and no electrons.
     *
     *  @throw None No throw guarantee.
     */
    OccupationString() noexcept = default;

    /** @brief Creates a determinant with @p n_orbitals empty orbitals.
     *
     *  @param[in] n_orbitals The number of spatial orbitals.
     *
     *  @throw std::bad_alloc if there is a problem allocating the occupation
     *                        strings. Strong throw guarantee.
     */
    explicit OccupationString(size_type n_orbitals);

    /** @brief Creates a determinant with the given occupied orbitals.
     *
     *  @param[in] n_orbitals The number of spatial orbitals.
     *  @param[in] alpha The indices of the occupied @f$\alpha@f$ orbitals.
     *  @param[in] beta The indices of the occupied @f$\beta@f$ orbitals.
     *
     *  @throw std::out_of_range if an index in @p alpha or @p beta is not in
     *                           the range [0, n_orbitals). Strong throw
     *                           guarantee.
     *  @throw std::invalid_argument if an index appears more than once in
     *                               @p alpha or in @p beta. Strong throw
     *                               guarantee.
     *  @throw std::bad_alloc if there is a problem allocating the occupation
     *                        strings. Strong throw guarantee.
     */
    OccupationString(size_type n_orbitals, const index_vector& alpha,
                     const index_vector& beta);

    /** @brief The number of spatial orbitals.
     *
     *  @return The number of spatial orbitals, occupied or not.
     *
     *  @throw None No throw guarantee.
     */
    size_type n_orbitals() const noexcept { return m_alpha_.size(); }

    /** @brief The number of electrons with spin @p spin.
     *
     *  @param[in] spin The spin of the electrons to count.
     *
     *  @return The number of occupied spin orbitals with spin @p spin.
     *
     *  @throw None No throw guarantee.
     */
    size_type n_electrons(Spin spin) const noexcept {
        return occupations(spin).count();
    }

    /** @brief Is the spin orbital (@p orbital, @p spin) occupied?
     *
     *  @param[in] spin The spin of the spin orbital.
     *  @param[in] orbital The index of the spatial orbital.
     *
     *  @return True if the spin orbital is occupied and false otherwise.
     *
     *  @throw std::out_of_range if @p orbital is not in the range
     *                           [0, n_orbitals()). Strong throw guarantee.
     */
    bool is_occupied(Spin spin, size_type orbital) const;

    /** @brief The indices of the occupied orbitals with spin @p spin.
     *
     *  @param[in] spin The spin of the occupied orbitals.
     *
     *  @return The indices of the occupied orbitals, in ascending order.
     *
     *  @throw std::bad_alloc if there is a problem allocating the return.
     *                        Strong throw guarantee.
     */
    index_vector occupied(Spin spin) const;

    /** @brief The occupation string of spin @p spin.
     *
     *  @param[in] spin The spin whose occupation string is returned.
     *
     *  @return A string whose bit @f$p@f$ is set if orbital @f$p@f$ is
     *          occupied by an electron with spin @p spin.
     *
     *  @throw None No throw guarantee.
     */
    const bitset_type& occupations(Spin spin) const noexcept {
        return spin == Spin::alpha ? m_alpha_ : m_beta_;
    }

    /** @brief Moves an electron of spin @p spin from @p from to @p to.
     *
     *  @param[in] spin The spin of the electron to move.
     *  @param[in] from The index of the orbital the electron leaves. Must be
     *                  occupied by an electron with spin @p spin.
     *  @param[in] to The index of the orbital the electron enters. Must not
     *                be occupied by an electron with spin @p spin.
     *
     *  @throw std::out_of_range if @p from or @p to is not in the range
     *                           [0, n_orbitals()). Strong throw guarantee.
     *  @throw std::invalid_argument if @p from is empty or @p to is occupied.
     *                               Strong throw guarantee.
     */
    void excite(Spin spin, size_type from, size_type to);

    /** @brief The excitation level of @p other relative to *this.
     *
     *  The excitation level is the number of electrons which must be moved to
     *  turn *this into @p other, *i.e.*, half the number of spin orbitals
     *  which are occupied in one determinant but not the other. Only
     *  excitations which preserve the number of electrons of each spin are
     *  considered.
     *
     *  @param[in] other The determinant to compare against.
     *
     *  @return The number of electrons which differ between *this and
     *          @p other.
     *
     *  @throw std::invalid_argument if @p other has a different number of
     *                               orbitals, or a different number of
     *                               electrons of either spin, than *this.
     *                               Strong throw guarantee.
     */
    size_type excitation_level(const OccupationString& other) const;

    /** @brief Is *this value equal to @p rhs?
     *
     *  Two determinants are value equal if they have the same number of
     *  orbitals and the same spin orbitals are occupied in both.
     *
     *  @param[in] rhs The determinant to compare against.
     *
     *  @return True if *this is value equal to @p rhs and false otherwise.
     *
     *  @throw None No throw guarantee.
     */
    bool operator==(const OccupationString& rhs) const noexcept {
        return m_alpha_ == rhs.m_alpha_ && m_beta_ == rhs.m_beta_;
    }

    /** @brief Is *this different from @p rhs?
     *
     *  @param[in] rhs The determinant to compare against.
     *
     *  @return False if *this is value equal to @p rhs and true otherwise.
     *
     *  @throw None No throw guarantee.
     */
    bool operator!=(const OccupationString& rhs) const noexcept {
        return !(*this == rhs);
    }

private:
    /// Implements the non-const occupations, for mutating a string
    bitset_type& occupations_(Spin spin) noexcept {
        return spin == Spin::alpha ? m_alpha_ : m_beta_;
    }

    /// The occupation string of the alpha electrons
    bitset_type m_alpha_;

    /// The occupation string of the beta electrons
    bitset_type m_beta_;
};

} // namespace chemist::wavefunction
