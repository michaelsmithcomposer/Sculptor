#include "types.hpp"

namespace sculptor::lang {

    ccColor4F Color::to4f() {
        return ccc4f(r, g, b, 1);
    }
    ccColor3B Color::to3b() {
        return ccc3BFromccc4F(to4f());
    }
    Color Color::from4f(ccColor4F c) {
        return Color{c.r, c.g, c.b};
    }
    Color Color::from3b(ccColor3B c) {            
        return Color::from4f(ccc4FFromccc3B(c));
    }
    Color Color::from4b(ccColor4B c) {
        return Color::from4f(ccc4FFromccc4B(c));
    }
    Color Color::toOklab() {
        float l = 0.4122214708f * r + 0.5363325363f * g + 0.0514459929f * b;
        float m = 0.2119034982f * r + 0.6806995451f * g + 0.1073969566f * b;
        float s = 0.0883024619f * r + 0.2817188376f * g + 0.6299787005f * b;        
        float l_ = cbrtf(l);
        float m_ = cbrtf(m);
        float s_ = cbrtf(s);        
        return Color {
            0.2104542553f*l_ + 0.7936177850f*m_ - 0.0040720468f*s_,
            1.9779984951f*l_ - 2.4285922050f*m_ + 0.4505937099f*s_,
            0.0259040371f*l_ + 0.7827717662f*m_ - 0.8086757660f*s_,
        };
    }
    Color Color::toRgb() {
        float l_ = r + 0.3963377774f * g + 0.2158037573f * b;
        float m_ = r - 0.1055613458f * g - 0.0638541728f * b;
        float s_ = r - 0.0894841775f * g - 1.2914855480f * b;    
        float l = l_*l_*l_;
        float m = m_*m_*m_;
        float s = s_*s_*s_;    
        return {
            +4.0767416621f * l - 3.3077115913f * m + 0.2309699292f * s,
            -1.2684380046f * l + 2.6097574011f * m - 0.3413193965f * s,
            -0.0041960863f * l - 0.7034186147f * m + 1.7076147010f * s,
        };
    }
    Hsv Color::toHsv() const {        
        float mr = std::max(r, 0.0001f);
        float mg = std::max(g, 0.0001f);
        float mb = std::max(b, 0.0001f);
        float max = std::max({mr, mg, mb});
        float d = max - std::min({mr, mg, mb});
    
        float h = d == 0.f ? 0.f
                : 60.f * (max == mr ? (mg - mb) / d
                        : max == mg ? (mb - mr) / d + 2.f
                                  : (mr - mg) / d + 4.f);
    
        return Hsv{h, max > 0 ? d / max : 0, max};
    }

    string typeName(const Value& value) {
        return std::visit(
            overloaded{
                [](float _)         { return typeName<float>(); },
                [](bool _)          { return typeName<bool>(); },
                [](Point _)         { return typeName<Point>(); },
                [](Line _)          { return typeName<Line>(); },
                [](Triangle _)      { return typeName<Triangle>(); },                
                [](Box _)           { return typeName<Box>(); },
                [](Transform _)     { return typeName<Transform>(); },
                [](ObjectId _)      { return typeName<ObjectId>(); },
                [](ColorChannel _)  { return typeName<ColorChannel>(); },
                [](Color _)         { return typeName<Color>(); },
                [](Hsv _)           { return typeName<Hsv>(); },
                [](List _)          { return typeName<List>(); },
                [](auto)            { return typeName<std::monostate>(); },
            }, 
            value
        );
    }    

    Value defaultValue(const Value& value) {
        return std::visit(
            [](const auto& v) -> Value { return std::decay_t<decltype(v)>{}; }, 
            value
        );
    }  

    string listAsString(const List& list) {
        if (list.elements.empty()) return "[]";
        string result = "[" + valueAsString(list.elements.front());
        for (int i = 1; i < list.elements.size(); i++) {
            result += (", " + valueAsString(list.elements[i]));
        }
        result += "]";
        return result;
    }

    string valueAsString(const Value& value) {
        return std::visit(
            overloaded{
                [](float v)         { return fmt::format("{}", v); },
                [](bool v)          { return fmt::format("{}", v); },
                [](Point v)         { return fmt::format("Point({}, {})", v.x, v.y); },
                [](Line v)          { return fmt::format("Line(Point({}, {}), Point({}, {}))", v.a.x, v.a.y, v.b.x, v.b.y); },
                [](Triangle v)      { return fmt::format("Triangle(Point({}, {}), Point({}, {}), Point({}, {}))", v.a.x, v.a.y, v.b.x, v.b.y, v.c.x, v.c.y); },                
                [](Box v)           { return fmt::format("Box(Point({}, {}), Point({}, {}), {})", v.a.x, v.a.y, v.b.x, v.b.y, v.width); },
                [](Transform v)     { return fmt::format("Transform(Point({}, {}), Point({}, {}), Point({}, {}), {}, {})", v.position.x, v.position.y, v.rotation.x, v.rotation.y, v.scale.x, v.scale.y, v.flipX, v.flipY); },
                [](ObjectId v)      { return fmt::format("ObjectId({})", v.value); },
                [](ColorChannel v)  { return fmt::format("ColorChannel({})", v.value); },
                [](Color v)         { return fmt::format("Color({}, {}, {})", v.r, v.g, v.b); },
                [](Hsv v)           { return fmt::format("Hsv({}, {}, {}, {}, {})", v.h, v.s, v.v, v.absS, v.absV); },
                [](List v)          { return listAsString(v); },
                [](auto)            { return string{}; },
            }, 
            value
        );
    }   
    

    Result<Value> mix(Value& a, Value& b, float t) {
        return std::visit(
            overloaded{
                [&](float l, float r)                -> Result<Value> { return Ok(lerp(l, r, t)); },
                [&](bool l, bool r)                  -> Result<Value> { return Ok(lerp(l, r, t)); },
                [&](Point l, Point r)                -> Result<Value> { return Ok(lerp(l, r, t)); },
                [&](Line l, Line r)                  -> Result<Value> { return Ok(Line{lerp(l.a, r.a, t), lerp(l.b, r.b, t)}); },
                [&](Triangle l, Triangle r)          -> Result<Value> { return Ok(Triangle{lerp(l.a, r.a, t), lerp(l.b, r.b, t), lerp(l.c, r.c, t)});  },                
                [&](Box l, Box r)                    -> Result<Value> { return Ok(Box{lerp(l.a, r.a, t), lerp(l.b, r.b, t), lerp(l.width, r.width, t)}); },
                [&](Transform l, Transform r)        -> Result<Value> { return Ok(Transform{lerp(l.position, r.position, t), lerp(l.rotation, r.rotation, t), lerp(l.scale, r.scale, t), lerp(l.flipX, r.flipX, t), lerp(l.flipY, r.flipY, t)}); },
                [&](ObjectId l, ObjectId r)          -> Result<Value> { return Ok(ObjectId{static_cast<int>(lerp(static_cast<float>(l.value), static_cast<float>(r.value), t))}); },
                [&](ColorChannel l, ColorChannel r)  -> Result<Value> { return Ok(ColorChannel{static_cast<int>(lerp(static_cast<float>(l.value), static_cast<float>(r.value), t))});  },
                [&](Color l, Color r)                -> Result<Value> { 
                    Color okL = l.toOklab();
                    Color okR = r.toOklab();
                    Color okMix = {lerp(okL.r, okR.r, t), lerp(okL.g, okR.g, t), lerp(okL.b, okR.b, t)};
                    return Ok(okMix.toRgb());
                },
                [&](Hsv l, Hsv r)                    -> Result<Value> { return Ok(Hsv{lerp(l.h, r.h, t), lerp(l.s, r.s, t), lerp(l.v, r.v, t), lerp(l.absS, r.absS, t), lerp(l.absV, r.absV, t)}); },
                [&](List l, List r)                  -> Result<Value> { 
                    if (l.elements.size() != r.elements.size()) return Err("");
                    List list;
                    for (int i = 0; i < l.elements.size(); i++) {
                        GEODE_UNWRAP_INTO(Value v, mix(l.elements[i], r.elements[i], t));
                        list.elements.push_back(v);
                    }                        
                    return Ok(list);
                },
                [&](auto, auto)                      -> Result<Value> { return Err(""); },
            }, 
            a,
            b
        ); 
    }

    Result<Value> getValueField(const Value& value, const string& name) {
        return std::visit(
            overloaded {
                [&](Point value) -> Result<Value> {
                    if (name == "x") return Ok(static_cast<float>(value.x));
                    if (name == "y") return Ok(static_cast<float>(value.y));
                    return Err("");                    
                },
                [&](Line value) -> Result<Value> {
                    if (name == "a") return Ok(value.a);
                    if (name == "b") return Ok(value.b);
                    return Err(""); 
                },
                [&](Triangle value) -> Result<Value> {
                    if (name == "a") return Ok(value.a);
                    if (name == "b") return Ok(value.b);
                    if (name == "c") return Ok(value.c);
                    return Err(""); 
                },
                [&](Box value) -> Result<Value> {
                    if (name == "a") return Ok(value.a);
                    if (name == "b") return Ok(value.b);
                    if (name == "width") return Ok(value.width);					
                    return Err(""); 
                },
                [&](Transform value) -> Result<Value> {
                    if (name == "position") return Ok(value.position);
                    if (name == "rotation") return Ok(value.rotation);
                    if (name == "scale") return Ok(value.scale); 
                    if (name == "flipX") return Ok(value.flipX);
                    if (name == "flipY") return Ok(value.flipY);
                    return Err(""); 
                },
                [&](Color value) -> Result<Value> {
                    if (name == "r") return Ok(value.r);
                    if (name == "g") return Ok(value.g);
                    if (name == "b") return Ok(value.b);                    
                    return Err(""); 
                },
                [&](Hsv value) -> Result<Value> {
                    if (name == "h") return Ok(value.h);
                    if (name == "s") return Ok(value.s);
                    if (name == "v") return Ok(value.v); 
                    if (name == "absS") return Ok(value.absS);
                    if (name == "absV") return Ok(value.absV);
                    return Err(""); 
                },
                [&](auto) -> Result<Value> {
                    return Err(""); 
                }
            },
            value
        );
    }

    Result<> setValueField(Value& value, const string& name, const Value& fieldValue) {
        return std::visit(
            overloaded {
                [&](Point& value) -> Result<> {
                    if (name == "x") { GEODE_UNWRAP_INTO(value.x, as<float>(fieldValue)); return Ok(); };
                    if (name == "y") { GEODE_UNWRAP_INTO(value.y, as<float>(fieldValue)); return Ok(); };  
                    return Err("");                                     
                },
                [&](Line& value) -> Result<> {
                    if (name == "a") { GEODE_UNWRAP_INTO(value.a, as<Point>(fieldValue)); return Ok(); };
                    if (name == "b") { GEODE_UNWRAP_INTO(value.b, as<Point>(fieldValue)); return Ok(); };  
                    return Err("");   
                },
                [&](Triangle& value) -> Result<> {
                    if (name == "a") { GEODE_UNWRAP_INTO(value.a, as<Point>(fieldValue)); return Ok(); };
                    if (name == "b") { GEODE_UNWRAP_INTO(value.b, as<Point>(fieldValue)); return Ok(); };  
                    if (name == "c") { GEODE_UNWRAP_INTO(value.c, as<Point>(fieldValue)); return Ok(); };  
                    return Err("");   
                },
                [&](Box& value) -> Result<> {
                    if (name == "a") { GEODE_UNWRAP_INTO(value.a, as<Point>(fieldValue)); return Ok(); };
                    if (name == "b") { GEODE_UNWRAP_INTO(value.b, as<Point>(fieldValue)); return Ok(); };  
                    if (name == "width") { GEODE_UNWRAP_INTO(value.width, as<float>(fieldValue)); return Ok(); };  
                    return Err(""); 
                },
                [&](Transform& value) -> Result<> {
                    if (name == "position") { GEODE_UNWRAP_INTO(value.position, as<Point>(fieldValue)); return Ok(); };
                    if (name == "rotation") { GEODE_UNWRAP_INTO(value.rotation, as<Point>(fieldValue)); return Ok(); };  
                    if (name == "scale") { GEODE_UNWRAP_INTO(value.scale, as<Point>(fieldValue)); return Ok(); };  
                    if (name == "flipX") { GEODE_UNWRAP_INTO(value.flipX, as<bool>(fieldValue)); return Ok(); };  
                    if (name == "flipY") { GEODE_UNWRAP_INTO(value.flipY, as<bool>(fieldValue)); return Ok(); };  
                    return Err(""); 
                },
                [&](Color& value) -> Result<> {
                    if (name == "r") { GEODE_UNWRAP_INTO(value.r, as<float>(fieldValue)); return Ok(); };
                    if (name == "g") { GEODE_UNWRAP_INTO(value.g, as<float>(fieldValue)); return Ok(); };  
                    if (name == "b") { GEODE_UNWRAP_INTO(value.b, as<float>(fieldValue)); return Ok(); };  
                    return Err("");  
                },
                [&](Hsv& value) -> Result<> {
                    if (name == "h") { GEODE_UNWRAP_INTO(value.h, as<float>(fieldValue)); return Ok(); };
                    if (name == "s") { GEODE_UNWRAP_INTO(value.s, as<float>(fieldValue)); return Ok(); };  
                    if (name == "v") { GEODE_UNWRAP_INTO(value.v, as<float>(fieldValue)); return Ok(); };  
                    if (name == "absS") { GEODE_UNWRAP_INTO(value.absS, as<bool>(fieldValue)); return Ok(); };  
                    if (name == "absV") { GEODE_UNWRAP_INTO(value.absV, as<bool>(fieldValue)); return Ok(); };  
                    return Err(""); 
                },
                [&](auto) -> Result<> {
                    return Err(""); 
                }
            },
            value
        );
    }  

    Result<> setValueFields(Value& value, const std::span<Identifier>& fields, const Value& fieldValue) {
        auto field = fields.front();
        if (fields.size() == 1) return setValueField(value, field.name, fieldValue);      
        GEODE_UNWRAP_INTO(Value inner, getValueField(value, field.name));
        GEODE_UNWRAP(setValueFields(inner, fields.subspan(1), fieldValue));            
        return setValueField(value, field.name, inner);            
    } 
    

}