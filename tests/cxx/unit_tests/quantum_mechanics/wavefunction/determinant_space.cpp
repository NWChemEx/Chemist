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

#include "../test_qm.hpp"
#include <chemist/quantum_mechanics/wavefunction/determinant_space.hpp>

using chemist::wavefunction::DeterminantSpace;
using chemist::wavefunction::MOs;
using chemist::wavefunction::OccupationString;

namespace {

/// The CISD occupation strings of a two-electron, two-orbital system
auto two_orbital_cisd_strings() {
    return std::vector<OccupationString>{
      OccupationString(2, {0}, {0}), OccupationString(2, {1}, {0}),
      OccupationString(2, {0}, {1}), OccupationString(2, {1}, {1})};
}

} // namespace

TEST_CASE("DeterminantSpace") {
    auto mos  = test_chemist::h2_mos();
    auto dets = two_orbital_cisd_strings();

    DeterminantSpace defaulted;
    DeterminantSpace space(mos, dets);

    SECTION("Ctors") {
        SECTION("Default") {
            REQUIRE(defaulted.size() == 0);
            REQUIRE(defaulted.orbitals() == MOs{});
        }

        SECTION("Value") {
            REQUIRE(space.size() == 4);
            REQUIRE(space.orbitals() == mos);
            for(std::size_t i = 0; i < dets.size(); ++i)
                REQUIRE(space.at(i) == dets[i]);
        }

        SECTION("Throws if a determinant has the wrong number of orbitals") {
            dets.push_back(OccupationString(3, {0}, {0}));
            REQUIRE_THROWS_AS(DeterminantSpace(mos, dets),
                              std::invalid_argument);
        }

        SECTION("Copy") {
            DeterminantSpace copy(space);
            REQUIRE(copy == space);
        }

        SECTION("Move") {
            DeterminantSpace corr(space);
            DeterminantSpace moved(std::move(space));
            REQUIRE(moved == corr);
        }

        SECTION("Copy assignment") {
            DeterminantSpace copy;
            auto pcopy = &(copy = space);
            REQUIRE(pcopy == &copy);
            REQUIRE(copy == space);
        }

        SECTION("Move assignment") {
            DeterminantSpace corr(space);
            DeterminantSpace moved;
            auto pmoved = &(moved = std::move(space));
            REQUIRE(pmoved == &moved);
            REQUIRE(moved == corr);
        }
    }

    SECTION("at") {
        REQUIRE(space.at(3) == OccupationString(2, {1}, {1}));
        REQUIRE_THROWS_AS(space.at(4), std::out_of_range);
    }

    SECTION("Iteration") {
        std::vector<OccupationString> visited(space.begin(), space.end());
        REQUIRE(visited == dets);
        REQUIRE(defaulted.begin() == defaulted.end());
    }

    SECTION("Comparisons") {
        REQUIRE(space == DeterminantSpace(mos, dets));
        REQUIRE_FALSE(space != DeterminantSpace(mos, dets));

        SECTION("Different determinants") {
            dets.pop_back();
            REQUIRE(space != DeterminantSpace(mos, dets));
        }

        SECTION("Same determinants in a different order") {
            std::swap(dets[1], dets[2]);
            REQUIRE(space != DeterminantSpace(mos, dets));
        }

        SECTION("Different orbitals") {
            tensorwrapper::Tensor c({{1.0, 0.0}, {0.0, 1.0}});
            MOs other(test_chemist::h2_aos(), c);
            REQUIRE(space != DeterminantSpace(other, dets));
        }
    }

    SECTION("VectorSpace API") {
        const chemist::wavefunction::VectorSpace& base = space;
        REQUIRE(base.size() == 4);

        auto pclone = base.clone();
        REQUIRE(pclone->are_equal(space));

        REQUIRE(base.are_equal(DeterminantSpace(mos, dets)));
        REQUIRE(base.are_different(defaulted));
        REQUIRE(base.are_different(mos));
    }
}
