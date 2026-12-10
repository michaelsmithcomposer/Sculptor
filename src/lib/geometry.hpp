#pragma once

#include "external/clipper2/clipper.h"
#include "utilities.hpp"

namespace sculptor {

	using namespace Clipper2Lib;	

	struct Line {		
		CCPoint a;
		CCPoint b;		

		bool isVertical() const;
		float length() const;
		std::optional<float> gradient() const;
		
		std::optional<CCPoint> evaluateAt(float x) const;
		CCPoint lerp(float t) const;

		float inverseLerp(CCPoint point) const;
		CCPoint projectionOf(CCPoint point) const;
		bool contains(CCPoint point) const;

		bool isCoincident(const Line& other) const;
		bool operator==(const Line&) const = default;

	};
	using Lines = std::vector<Line>;

	struct Triangle {
		CCPoint a;
		CCPoint b;
		CCPoint c;

		bool operator==(const Triangle&) const = default;
	};
	using Triangles = std::vector<Triangle>;

	struct Box {
		CCPoint a;
		CCPoint b;
		float width;

		bool operator==(const Box&) const = default;
	};
	using Boxes = std::vector<Box>;

	struct Path {
		CCPoints points;

		Path() : points({}) {}
		Path(CCPoints points) : points(points) {}
		Path(PathD path);

		virtual Lines edges() const;

		float length() const;
		std::vector<float> lengths() const;
		float curvature() const;
		CCPoint centroid() const;
		CCRect bounds() const;	

		CCPoint lerp(float t) const;

		std::optional<float> inverseLerp(CCPoint point) const;	
		
		PathD toPathD() const;
	};
	using Paths = std::vector<Path>;

	struct ClosedPath : Path {
		using Path::Path;

		static ClosedPath fromCCRect(CCRect rect);

		Lines edges() const override;
	};
	using ClosedPaths = std::vector<ClosedPath>;

	struct BezierCurve : Path {
		using Path::Path;

		std::pair<BezierCurve, BezierCurve> split(float t);
		Path approximate(float quality);
		CCPoint evaluate(float t);	
	};

	
	inline CCPoint toCCPoint(PointD point) {
		return ccp(static_cast<float>(point.x), static_cast<float>(point.y));
	}
	inline PointD toPointD(CCPoint point) {
		return PointD{ point.x, point.y };
	}	
	inline CCRect toCCRect(RectD rect) {
		return CCRect{ static_cast<float>(rect.left), static_cast<float>(rect.top), static_cast<float>(rect.right - rect.left), static_cast<float>(rect.bottom - rect.top) };
	}

	inline bool pointNearPoints(CCPoint point, CCPoints points, float threshold) {
		for (const auto& p : points) {
			if (point.getDistance(p) < threshold) return true;
		}
		return false;
	}
	inline bool pointNearLines(CCPoint point, Lines lines, float threshold) {
		for (const auto& line : lines) {
			if (point.getDistance(line.projectionOf(point)) < threshold) return true;
		}
		return false;
	}

	inline void drawPath(CCDrawNode* drawNode, const Path& path, float thickness, ccColor4F color) {
		CCPoints points;
		for (const auto& edge : path.edges()) {
			points.push_back(edge.a);
			points.push_back(edge.b);
		}
		drawNode->drawLines(points.data(), points.size(), thickness, color);
	}

	inline void drawDashedPath(CCDrawNode* drawNode, const Path& path, float spacing, float width, float thickness, ccColor4F color) {
		Path dashed = Path();
		float count = std::floor(path.length() / spacing);	
		for (int i = 0; i < count; i++) {			
			dashed.points.push_back(path.lerp(i / count));
			dashed.points.push_back(path.lerp((i + width) / count));
		}
		drawNode->drawLines(dashed.points.data(), dashed.points.size(), thickness, color);
	}

}

#pragma region fmt

template <>
struct fmt::formatter<Clipper2Lib::PointD> {
	constexpr auto parse(fmt::format_parse_context& ctx) {
		return ctx.begin();
	}
	auto format(const Clipper2Lib::PointD& point, fmt::format_context& ctx) const {
		fmt::format_to(ctx.out(), "[{}, {}]", point.x, point.y);
		return ctx.out();
	}
};

template <>
struct fmt::formatter<sculptor::Line> {
	constexpr auto parse(fmt::format_parse_context& ctx) {
		return ctx.begin();
	}
	auto format(const sculptor::Line& line, fmt::format_context& ctx) const {
		fmt::format_to(ctx.out(), "Line: {} -> {}", line.a, line.b);
		return ctx.out();
	}
};

template <>
struct fmt::formatter<sculptor::Triangle> {
	constexpr auto parse(fmt::format_parse_context& ctx) {
		return ctx.begin();
	}
	auto format(const sculptor::Triangle& triangle, fmt::format_context& ctx) const {
		fmt::format_to(ctx.out(), "Triangle: {}, {}, {}", triangle.a, triangle.b, triangle.c);
		return ctx.out();
	}
};

template <>
struct fmt::formatter<sculptor::Box> {
	constexpr auto parse(fmt::format_parse_context& ctx) {
		return ctx.begin();
	}
	auto format(const sculptor::Box& quad, fmt::format_context& ctx) const {
		fmt::format_to(ctx.out(), "Box: {} -> {}; width: {}", quad.a, quad.b, quad.width);
		return ctx.out();
	}
};

#pragma endregion