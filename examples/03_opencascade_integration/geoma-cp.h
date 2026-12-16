#ifndef GEOMA_GEOMA_CP_H
#define GEOMA_GEOMA_CP_H

#include <BRepAdaptor_Curve.hxx>
#include <BRep_Tool.hxx>
#include <TopExp.hxx>
#include <TopoDS_Edge.hxx>
#include <TopoDS_Vertex.hxx>
#include <geoma/geoma.h>
#include <gp_Pnt2d.hxx>
#include <gp_Trsf2d.hxx>
#include <gp_Vec2d.hxx>


namespace MyTypes
{
  using Point = gp_Pnt2d;

  struct Segment
  {
    Point p1;
    Point p2;
  };

  struct Transform
  {
    double angle{};
    gp_Vec2d  translation;

    [[nodiscard]] Point
    apply(Point const& p) const;

    [[nodiscard]] Segment
    apply(Segment const& s) const;
  };


  [[nodiscard]]
  inline Point
  Transform::apply(Point const& p) const
  {
    gp_Trsf2d trsf;
    trsf.SetRotation(gp_Pnt2d(0.0, 0.0), angle);
    trsf.SetTranslationPart(gp_Vec2d(translation.X(), translation.Y()));

    return  gp_Pnt2d(p.X(), p.Y()).Transformed(trsf);
  }


  [[nodiscard]]
  inline Segment
  Transform::apply(Segment const& segment) const
  {
    return {.p1 = apply(segment.p1),
            .p2 = apply(segment.p2)};
  }

}


namespace geoma
{
  template <>
  struct point_traits<MyTypes::Point>
  {
    using point_type = MyTypes::Point;

    static double
    x(point_type const& p)
    {
      return p.X();
    }

    static double
    y(point_type const& p)
    {
      return p.Y();
    }

    static point_type
    make(double x, double y)
    {
      return {x, y};
    }
  };


  template <>
  struct segment_traits<MyTypes::Segment>
  {
    using segment_type = MyTypes::Segment;
    using point_type   = MyTypes::Point;

    static point_type
    p1(segment_type const& s)
    {
      return s.p1;
    }

    static point_type
    p2(segment_type const& s)
    {
      return s.p2;
    }

    static segment_type
    make(point_type p1, point_type p2)
    {
      return {.p1 = p1, .p2 = p2};
    }
  };


  template <>
  struct segment_traits<TopoDS_Edge>
  {
    using segment_type = TopoDS_Edge;
    using point_type   = gp_Pnt2d;

    [[nodiscard]]
    static bool
    is_valid(segment_type const& s)
    {
      return !s.IsNull() &&
             !BRep_Tool::Degenerated(s) &&
             BRepAdaptor_Curve(s).GetType() == GeomAbs_Line;
    }

    [[nodiscard]]
    static point_type
    p1(segment_type const& s)
    {
      auto const p = BRep_Tool::Pnt(TopExp::FirstVertex(s, true));
      return {p.X(), p.Y()};
    }

    [[nodiscard]]
    static point_type
    p2(segment_type const& s)
    {
      auto const p = BRep_Tool::Pnt(TopExp::LastVertex(s, true));
      return {p.X(), p.Y()};
    }
  };

  template <>
  struct transform_traits<MyTypes::Transform>
  {
    using transform_type = MyTypes::Transform;
    using point_type     = MyTypes::Point;
    using segment_type   = MyTypes::Segment;

    [[nodiscard]]
    static point_type
    apply(transform_type const& t, point_type const& p)
    {
      return t.apply(p);
    }

    [[nodiscard]]
    static segment_type
    apply(transform_type const& t, segment_type const& s)
    {
      return t.apply(s);
    }

    [[nodiscard]]
    static transform_type
    make(double angle, point_type const& translation)
    {
      return {.angle       = angle,
              .translation = gp_Vec2d{translation.XY()}};
    }
  };

  static_assert(TransformLike<MyTypes::Transform>);

  static_assert(PointLike<gp_Pnt2d>);

  static_assert(SegmentLike<MyTypes::Segment>);

  static_assert(
    SegmentViewLike<MyTypes::Segment>);

  static_assert(
    !SegmentLike<TopoDS_Edge>);

} // namespace geoma

#endif // GEOMA_GEOMA_CP_H