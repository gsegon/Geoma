// SPDX-FileCopyrightText: 2026 Gordan Segon
// SPDX-License-Identifier: MIT

#include "geoma-cp.h"

#include <BRepBuilderAPI_MakeEdge.hxx>
#include <TopoDS_Edge.hxx>
#include <gp_Ax2.hxx>
#include <gp_Circ.hxx>
#include <gp_Dir.hxx>
#include <gp_Pnt.hxx>
#include <iostream>
#include <numbers>
#include <stdexcept>
#include <vector>

int
main()
{
  constexpr double pi = std::numbers::pi_v<double>;

  std::vector<TopoDS_Edge> edges;

  // First straight edge.
  edges.push_back(
    BRepBuilderAPI_MakeEdge(gp_Pnt(0.5, 0, 0), gp_Pnt(1.0, 0, 0)).Edge());

  // Circular arc: unsupported segment geometry.
  edges.push_back(
    BRepBuilderAPI_MakeEdge(
      gp_Circ(gp_Ax2(gp_Pnt(0, 0, 0), gp_Dir(0, 0, 1)), 1.0), 0.0, pi / 2)
      .Edge());

  // Second straight edge.
  edges.push_back(
    BRepBuilderAPI_MakeEdge(gp_Pnt(0, 1.0, 0), gp_Pnt(0, 0.5, 0)).Edge());

  geoma::ToleranceConfig const tolerance_config{.tolerance = 1e-12};

  try
    {
      auto const segments =
        geoma::canonicalize<MyTypes::Segment>(edges.cbegin(),
                                              edges.cend(),
                                              tolerance_config);
    }
  catch (std::invalid_argument const& e)
    {
      std::cerr << "Canonicalization failed: " << e.what() << '\n';
      return 1;
    }

  return 0;
}