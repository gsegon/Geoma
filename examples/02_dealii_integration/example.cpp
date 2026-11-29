// SPDX-FileCopyrightText: 2026 Gordan Segon
// SPDX-License-Identifier: MIT

#include "geoma-cp.h"

#include <deal.II/grid/filtered_iterator.h>
#include <deal.II/grid/grid_generator.h>
#include <deal.II/grid/tria.h>

#include <iostream>
#include <iterator>

int
main()
{
  dealii::Triangulation<2> triangulation;

  dealii::GridGenerator::quarter_hyper_shell(
    triangulation, {0, 0},0.5, 1, 64, true);

  triangulation.refine_global(3);

  auto const faces_bd2 = dealii::filter_iterators(
    triangulation.active_face_iterators(),
    [](auto const& face) {
      return face->at_boundary() &&
             (face->boundary_id() == 2);
    });

  auto const faces_bd3 = dealii::filter_iterators(
  triangulation.active_face_iterators(),
  [](auto const& face) {
    return face->at_boundary() &&
           (face->boundary_id() == 3);
  });

  geoma::ToleranceConfig const tolerance_config{
    .tolerance = 1e-12
  };

  auto const segments_bd2 = geoma::canonicalize<MyTypes::Segment>(
    *faces_bd2.begin(),
    *faces_bd2.end(),
    tolerance_config);


  auto const segments_bd3 = geoma::canonicalize<MyTypes::Segment>(
  *faces_bd3.begin(),
  *faces_bd3.end(),
  tolerance_config);

  std::cout << "segments bd2: " << segments_bd2[0].p1 << " -> " << segments_bd2[0].p2 << "\n";
  std::cout << "segments bd3: " << segments_bd3[0].p1 << " -> " << segments_bd3[0].p2 << "\n";

   auto trans = geoma::find_transform<MyTypes::Transform>(segments_bd2, segments_bd3, {});

  std::cout << "Angle: " << trans->angle << '\n';
  std::cout << "Translation: " << trans->translation[0] << ", "
            << trans->translation[1] << '\n';

}