#ifndef GEOMA_GEOMA_CP_H
#define GEOMA_GEOMA_CP_H

#include <geoma/geoma.h>

#include <deal.II/base/point.h>
#include <deal.II/grid/tria_accessor.h>

namespace MyTypes
{
  using Point = dealii::Point<2>;

  struct Segment
  {
    Point p1;
    Point p2;
  };

  struct Transform
  {
    double angle{};
    Point  translation;

    [[nodiscard]] Point
    apply(Point const& p) const;

    [[nodiscard]] Segment
    apply(Segment const& s) const;
  };


  [[nodiscard]]
  inline Point
  Transform::apply(Point const& p) const
  {
    double const c = std::cos(angle);
    double const s = std::sin(angle);

    return Point(c * p[0] - s * p[1] + translation[0],
                 s * p[0] + c * p[1] + translation[1]);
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
  struct point_traits<dealii::Point<2>>
  {
    using point_type = dealii::Point<2>;

    static double
    x(point_type const& p)
    {
      return p[0];
    }

    static double
    y(point_type const& p)
    {
      return p[1];
    }

    static point_type
    make(double x, double y)
    {
      return point_type(x, y);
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
  struct segment_traits<dealii::TriaAccessor<1, 2, 2>>
  {
    using segment_type = dealii::TriaAccessor<1, 2, 2>;
    using point_type   = dealii::Point<2>;

    static point_type
    p1(segment_type const& s)
    {
      return s.vertex(0);
    }

    static point_type
    p2(segment_type const& s)
    {
      return s.vertex(1);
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
              .translation = translation};
    }
  };

  static_assert(TransformLike<MyTypes::Transform>);


  static_assert(PointLike<dealii::Point<2>>);

  static_assert(SegmentLike<MyTypes::Segment>);

  static_assert(
    SegmentViewLike<dealii::TriaAccessor<1, 2, 2>>);

  static_assert(
    !SegmentLike<dealii::TriaAccessor<1, 2, 2>>);

} // namespace geoma

#endif // GEOMA_GEOMA_CP_H