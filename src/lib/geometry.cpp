#include "geometry.hpp"

namespace sculptor {

	bool Line::isVertical() const {
		return isClose(a.x, b.x);
	}
	float Line::length() const {
		return a.getDistance(b);
	}
	std::optional<float> Line::gradient() const {
		if (isVertical()) return std::nullopt;
		return (b.y - a.y) / (b.x - a.x);
	}
	std::optional<CCPoint> Line::evaluateAt(float x) const {
		if (!isVertical()) {
			float y = *gradient() * (x - a.x) + a.y;
			if (rangeContains(a.x, b.x, x)) {
				return CCPoint{ x, y };
			}
		}
		return std::nullopt;
	}	
	CCPoint Line::lerp(float t) const {
		return a.lerp(b, t);
	}
	float Line::inverseLerp(CCPoint point) const {		
		if (isClose(a, b)) { return 0; };
		return a.getDistance(point) / this->length();		
	}
	CCPoint Line::projectionOf(CCPoint point) const {
		if (isVertical()) {
			float x = a.x;
			return CCPoint{ x, clamp(point.y, a.y, b.y) };
		}
		else {
			CCPoint projection = (point - b).project(a - b) + b;
			float x = clamp(projection.x, a.x, b.x);
			return *evaluateAt(x);
		}
	}
	bool Line::contains(CCPoint point) const {
		if (isVertical()) return isClose(point.x, a.x) && rangeContains(a.y, b.y, point.y);				
		auto result = evaluateAt(point.x);
		return result && isClose((*result).y, point.y);		
	}
	bool Line::isCoincident(const Line& other) const {
		return (isClose(a, other.a) && isClose(b, other.b)) || (isClose(a, other.b) && isClose(b, other.a));
	}

	Path::Path(PathD path) {		
		for (auto& point : path) {
			points.push_back(toCCPoint(point));
		}		
	}
	Lines Path::edges() const {
		Lines result;
		result.reserve(points.size() - 1);
		for (int i = 1; i < points.size(); i++) {
			result.emplace_back(points[i - 1], points[i]);
		}
		return result;
	}
	float Path::length() const {
		float result = 0;
		for (const auto& edge : edges()) {
			result += edge.length();
		}
		return result;
	}
	std::vector<float> Path::lengths() const {
		std::vector<float> result;
		auto e = edges();
		for (int i = 0; i < e.size(); i++) {
			result.push_back((i > 0 ? result[i - 1] : 0) + e[i].length());
		}	
		return result;
	}
	float Path::curvature() const {
		if (points.size() <= 2) {
			return 0;
		}
		float maxAngle = 0;
		auto e = edges();		
		for (int i = 1; i < e.size(); i++) {
			auto l = (e[i - 1].a - e[i - 1].b).normalize();
			auto r = (e[i].b - e[i].a).normalize();			
			maxAngle = std::max(maxAngle, acos(l.dot(r)));
		}
		return maxAngle;
	}
	CCPoint Path::centroid() const {	
		if (points.empty()) { return CCPoint{ 0, 0 }; };
		CCPoint result;
		for (const auto& point : points) {
			result = result + point;
		}
		return result * (1 / static_cast<float>(points.size()));	
	}
	CCRect Path::bounds() const {
		return toCCRect(GetBounds(toPathD()));
	}
	CCPoint Path::lerp(float t) const {
		int index = 0;
		float target = t * length();	
		auto l = lengths();

		for (int i = 0; i < l.size(); i++) {
			if (target <= l.at(i)) {
				index = i;
				break;
			}
		}
		
		Line line = Line{ points[index], points[(index + 1) % points.size()]};
		float offset = (index == 0) ? 0 : l.at(index - 1);
		float line_t = (target - offset) / line.length();
		return line.lerp(line_t);
	}
	std::optional<float> Path::inverseLerp(CCPoint point) const {
		auto e = edges();
		for (int i = 0; i < e.size(); i++) {
			auto edge = e[i];
			if (edge.contains(point)) {
				float size = static_cast<float>(points.size()) - 1;
				return std::lerp((i / size), ((i + 1) / size), edge.inverseLerp(point));
			}
		}
		return std::nullopt;
	}
	PathD Path::toPathD() const {
		if (points.empty()) return {};
		PathD result;
		for (const auto& point : points) {
			result.push_back(toPointD(point));
		}
		return result;
	}

	ClosedPath ClosedPath::fromCCRect(CCRect rect) {
		return ClosedPath({
			rect.origin,
			rect.origin + CCPoint{ rect.size.width, 0 },
			rect.origin + rect.size,
			rect.origin + CCPoint{ 0, rect.size.height }
		});
	}
	Lines ClosedPath::edges() const {
		Lines result = Path::edges();
		result.emplace_back(points.back(), points.front());
		return result;
	}

	std::pair<BezierCurve, BezierCurve> BezierCurve::split(float t) {
		Path path = points;
		auto left = BezierCurve({ path.points.front() });
		auto right = BezierCurve({ path.points.back() });

		int n = path.points.size();
		for (int order = 1; order < n; order++) {
			for (int i = 0; i < n - order; i++) {
				path.points[i] = sculptor::lerp(path.points[i], path.points[i + 1], t);
			}
			left.points.push_back(path.points.front());
			right.points.push_back(path.points[n - order - 1]);
		}
		std::ranges::reverse(right.points);

		return { left, right };
	}
	Path BezierCurve::approximate(float quality) {
		if (points.size() <= 2) {
			return Path(points);
		}
		else {
			int minEdges = 10;
			int maxEdges = 20;
			int lengthFactor = 5;
			int curveFactor = 1;

			float l = (length() / gdUnit) * lengthFactor;
			float c = (curvature() / PI) * curveFactor;
			int count = clamp(floor(std::max(quality, 0.1f) * l * c), minEdges, maxEdges);

			auto path = Path({ points.front() });
			for (int i = 1; i < count; i++) {
				float t = static_cast<float>(i) / count;
				path.points.push_back(evaluate(t));
			}
			path.points.push_back(points.back());

			return path;
		}
	}
	CCPoint BezierCurve::evaluate(float t) {
		Path path = points;
		int n = path.points.size();
		for (int order = 1; order < n; order++) {
			for (int i = 0; i < n - order; i++) {
				path.points[i] = sculptor::lerp(path.points[i], path.points[i + 1], t);
			}
			if (order == n - 1) {
				return path.points.front();
			}
		}
		return CCPoint{ 0, 0 };
	}	

}