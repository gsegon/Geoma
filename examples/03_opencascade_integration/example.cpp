// SPDX-FileCopyrightText: 2026 Gordan Segon
// SPDX-License-Identifier: MIT

#include "geoma-cp.h"

#include <BRepAdaptor_Curve.hxx>
#include <BRepBuilderAPI_MakeEdge.hxx>
#include <BRepBuilderAPI_MakeFace.hxx>
#include <BRepBuilderAPI_MakeWire.hxx>
#include <TopoDS_Edge.hxx>
#include <TopoDS_Face.hxx>
#include <gp_Ax2.hxx>
#include <gp_Circ.hxx>
#include <gp_Dir.hxx>
#include <gp_Pnt.hxx>
#include <iostream>
#include <numbers>
#include <vector>


static std::vector<TopoDS_Edge>
subdivide(TopoDS_Edge const& edge, unsigned int const n)
{
  BRepAdaptor_Curve const curve(edge);

  double const u0 = curve.FirstParameter();
  double const u1 = curve.LastParameter();
  double const du = (u1 - u0) / n;

  std::vector<TopoDS_Edge> edges;
  edges.reserve(n);

  for (unsigned int i = 0; i < n; ++i)
    {
      edges.push_back(BRepBuilderAPI_MakeEdge(curve.Value(u0 + i * du),
                                              curve.Value(u0 + (i + 1) * du))
                        .Edge());
    }

  return edges;
}

int
main()
{
  constexpr double r0 = 0.5;
  constexpr double r1 = 1.0;
  constexpr double pi = std::numbers::pi_v<double>;

  gp_Ax2 const axes(gp_Pnt(0, 0, 0), gp_Dir(0, 0, 1), gp_Dir(1, 0, 0));

  // Circular boundaries
  TopoDS_Edge inner =
    BRepBuilderAPI_MakeEdge(gp_Circ(axes, r0), 0.0, pi / 2).Edge();

  TopoDS_Edge outer =
    BRepBuilderAPI_MakeEdge(gp_Circ(axes, r1), 0.0, pi / 2).Edge();

  // Radial boundaries
  TopoDS_Edge const bd2 =
    BRepBuilderAPI_MakeEdge(gp_Pnt(0, r0, 0), gp_Pnt(0, r1, 0)).Edge();

  TopoDS_Edge const bd3 =
    BRepBuilderAPI_MakeEdge(gp_Pnt(r0, 0, 0), gp_Pnt(r1, 0, 0)).Edge();

  // Construct the quarter-annulus face.
  BRepBuilderAPI_MakeWire wire;
  wire.Add(bd3);
  wire.Add(outer);
  wire.Add(bd2);
  wire.Add(inner);

  TopoDS_Face const face = BRepBuilderAPI_MakeFace(wire.Wire(), true).Face();

  // Subdivide the radial boundaries.
  auto const edges_bd2 = subdivide(bd2, 15);
  auto const edges_bd3 = subdivide(bd3, 8);

  geoma::ToleranceConfig const tolerance_config{.tolerance = 1e-12};

  auto const segments_bd2 =
    geoma::canonicalize<MyTypes::Segment>(edges_bd2.begin(),
                                          edges_bd2.end(),
                                          tolerance_config);

  auto const segments_bd3 =
    geoma::canonicalize<MyTypes::Segment>(edges_bd3.begin(),
                                          edges_bd3.end(),
                                          tolerance_config);

  std::cout << "segments bd2: " << segments_bd2[0].p1.X() << ", "
            << segments_bd2[0].p1.Y() << " -> " << segments_bd2[0].p2.X()
            << ", " << segments_bd2[0].p2.Y() << "\n";
  std::cout << "segments bd3: " << segments_bd3[0].p1.X() << ", "
            << segments_bd3[0].p1.Y() << " -> " << segments_bd3[0].p2.X()
            << ", " << segments_bd3[0].p2.Y() << "\n";

  auto const trans =
    geoma::find_transform<MyTypes::Transform>(segments_bd2, segments_bd3, {});

  if (!trans)
    return 1;

  std::cout << "Angle: " << trans->angle << '\n';
  std::cout << "Translation: " << trans->translation.X() << ", "
            << trans->translation.Y() << '\n';
}