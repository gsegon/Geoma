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

  dealii::GridGenerator::hyper_cube(
    triangulation, 0.0, 1.0, true);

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

  std::cout << "Canonicalized segments: "
            << segments_bd2.size() << '\n';

   auto trans = geoma::implementation_vdev::find_transform<MyTypes::Segment, MyTypes::Transform>(segments_bd2, segments_bd3, {});

}