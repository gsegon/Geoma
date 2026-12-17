// SPDX-FileCopyrightText: 2026 Gordan Segon
// SPDX-License-Identifier: MIT

#include "geoma-cp.h"

#include <BRepAdaptor_Curve.hxx>
#include <BRepBuilderAPI_MakeEdge.hxx>
#include <BRepBuilderAPI_MakeFace.hxx>
#include <BRepBuilderAPI_MakeWire.hxx>
#include <BRepMesh_IncrementalMesh.hxx>
#include <TopExp_Explorer.hxx>
#include <TopTools_DataMapOfShapeInteger.hxx>
#include <TopTools_IndexedMapOfShape.hxx>
#include <TopoDS.hxx>
#include <TopoDS_Edge.hxx>
#include <TopoDS_Face.hxx>
#include <gp_Ax2.hxx>
#include <gp_Circ.hxx>
#include <gp_Dir.hxx>
#include <gp_Pnt.hxx>
#include <iostream>
#include <numbers>
#include <ranges>
#include <vector>


[[nodiscard]]
static auto
edge_range(
  NCollection_IndexedMap<TopoDS_Shape, TopTools_ShapeMapHasher> const& edges)
{
  return std::views::iota(1, edges.Extent() + 1)
    | std::views::transform(
        [&edges](int const i) -> TopoDS_Edge const&
        {
          return TopoDS::Edge(edges(i));
        });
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

  NCollection_DataMap<TopoDS_Shape, int, TopTools_ShapeMapHasher> boundary_ids;

  // Construct the quarter-annulus face.
  BRepBuilderAPI_MakeWire wire;
  wire.Add(bd3);
  wire.Add(outer);
  wire.Add(bd2);
  wire.Add(inner);

  auto const add_edge = [&](TopoDS_Edge const& edge, int const id)
  {
    wire.Add(edge);

    if (!wire.IsDone())
      throw std::runtime_error("Failed to add edge to wire");

    boundary_ids.Bind(wire.Edge(), id);
  };

  add_edge(bd3,   3);
  add_edge(outer, 1);
  add_edge(bd2,   2);
  add_edge(inner, 0);

  TopoDS_Face const face = BRepBuilderAPI_MakeFace(wire.Wire(), true).Face();

  BRepMesh_IncrementalMesh mesh(face, 0.001);
  TopLoc_Location location;

  auto const triangulation =
    BRep_Tool::Triangulation(face, location);

  NCollection_IndexedMap<TopoDS_Shape, TopTools_ShapeMapHasher> edges;
  TopExp::MapShapes(face, TopAbs_EDGE, edges);

  // edge views by id
  auto edges_bd2 = edge_range(edges)
    | std::views::filter([&](auto const& edge)
      {
        return boundary_ids.IsBound(edge) &&
               boundary_ids.Find(edge) == 2;
      });

  auto edges_bd3 = edge_range(edges)
    | std::views::filter([&](auto const& edge)
      {
        return boundary_ids.IsBound(edge) &&
               boundary_ids.Find(edge) == 3;
      });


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