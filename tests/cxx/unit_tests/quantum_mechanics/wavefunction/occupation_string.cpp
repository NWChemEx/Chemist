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

#include "../../catch.hpp"
#include <chemist/quantum_mechanics/wavefunction/occupation_string.hpp>

using chemist::Spin;
using chemist::wavefunction::OccupationString;
using index_vector = OccupationString::index_vector;

TEST_CASE("OccupationString") {
    OccupationString defaulted;
    OccupationString empty(4);
    OccupationString det(4, {0, 2}, {1});

    SECTION("Ctors") {
        SECTION("Default") {
            REQUIRE(defaulted.n_orbitals() == 0);
            REQUIRE(defaulted.n_electrons(Spin::alpha) == 0);
            REQUIRE(defaulted.n_electrons(Spin::beta) == 0);
        }

        SECTION("Number of orbitals") {
            REQUIRE(empty.n_orbitals() == 4);
            REQUIRE(empty.n_electrons(Spin::alpha) == 0);
            REQUIRE(empty.n_electrons(Spin::beta) == 0);
        }

        SECTION("Occupied orbitals") {
            REQUIRE(det.n_orbitals() == 4);
            REQUIRE(det.occupied(Spin::alpha) == index_vector{0, 2});
            REQUIRE(det.occupied(Spin::beta) == index_vector{1});
        }

        SECTION("Occupied orbitals in any order") {
            REQUIRE(OccupationString(4, {2, 0}, {1}) == det);
        }

        SECTION("Throws if an orbital is out of range") {
            REQUIRE_THROWS_AS(OccupationString(4, {4}, {}), std::out_of_range);
            REQUIRE_THROWS_AS(OccupationString(4, {}, {4}), std::out_of_range);
        }

        SECTION("Throws if an orbital is occupied twice") {
            REQUIRE_THROWS_AS(OccupationString(4, {1, 1}, {}),
                              std::invalid_argument);
        }
    }

    SECTION("n_electrons") {
        REQUIRE(det.n_electrons(Spin::alpha) == 2);
        REQUIRE(det.n_electrons(Spin::beta) == 1);
    }

    SECTION("is_occupied") {
        REQUIRE(det.is_occupied(Spin::alpha, 0));
        REQUIRE_FALSE(det.is_occupied(Spin::alpha, 1));
        REQUIRE(det.is_occupied(Spin::beta, 1));
        REQUIRE_FALSE(det.is_occupied(Spin::beta, 0));
        REQUIRE_THROWS_AS(det.is_occupied(Spin::alpha, 4), std::out_of_range);
    }

    SECTION("occupied") {
        REQUIRE(empty.occupied(Spin::alpha).empty());
        REQUIRE(det.occupied(Spin::alpha) == index_vector{0, 2});
        REQUIRE(det.occupied(Spin::beta) == index_vector{1});
    }

    SECTION("occupations") {
        const auto& alpha = det.occupations(Spin::alpha);
        REQUIRE(alpha.size() == 4);
        REQUIRE(alpha.count() == 2);
        REQUIRE(alpha.test(0));
        REQUIRE(alpha.test(2));
        REQUIRE(det.occupations(Spin::beta).count() == 1);
    }

    SECTION("excite") {
        SECTION("Alpha") {
            det.excite(Spin::alpha, 2, 3);
            REQUIRE(det == OccupationString(4, {0, 3}, {1}));
        }

        SECTION("Beta") {
            det.excite(Spin::beta, 1, 0);
            REQUIRE(det == OccupationString(4, {0, 2}, {0}));
        }

        SECTION("Throws if the electron's orbital is empty") {
            REQUIRE_THROWS_AS(det.excite(Spin::alpha, 1, 3),
                              std::invalid_argument);
            REQUIRE(det ==
                    OccupationString(4, {0, 2}, {1})); // Strong guarantee
        }

        SECTION("Throws if the target orbital is occupied") {
            REQUIRE_THROWS_AS(det.excite(Spin::alpha, 0, 2),
                              std::invalid_argument);
        }

        SECTION("Throws if an orbital is out of range") {
            REQUIRE_THROWS_AS(det.excite(Spin::alpha, 0, 4), std::out_of_range);
            REQUIRE_THROWS_AS(det.excite(Spin::alpha, 4, 1), std::out_of_range);
        }
    }

    SECTION("excitation_level") {
        REQUIRE(det.excitation_level(det) == 0);
        REQUIRE(det.excitation_level(OccupationString(4, {0, 3}, {1})) == 1);
        REQUIRE(det.excitation_level(OccupationString(4, {0, 3}, {2})) == 2);
        REQUIRE(det.excitation_level(OccupationString(4, {1, 3}, {2})) == 3);

        SECTION("Throws if the number of orbitals differs") {
            OccupationString other(5, {0, 2}, {1});
            REQUIRE_THROWS_AS(det.excitation_level(other),
                              std::invalid_argument);
        }

        SECTION("Throws if the number of electrons of a spin differs") {
            OccupationString other(4, {0}, {1, 2});
            REQUIRE_THROWS_AS(det.excitation_level(other),
                              std::invalid_argument);
        }
    }

    SECTION("Comparisons") {
        REQUIRE(det == OccupationString(4, {0, 2}, {1}));
        REQUIRE_FALSE(det != OccupationString(4, {0, 2}, {1}));

        // Different occupations
        REQUIRE(det != OccupationString(4, {0, 2}, {2}));

        // Same occupations of different spins
        REQUIRE(OccupationString(4, {0}, {1}) != OccupationString(4, {1}, {0}));

        // Different number of orbitals
        REQUIRE(det != OccupationString(5, {0, 2}, {1}));
        REQUIRE(defaulted == OccupationString(0));
    }
}
