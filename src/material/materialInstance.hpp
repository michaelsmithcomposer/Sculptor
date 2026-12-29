#pragma once
#include "lib/utilities.hpp"
#include "lang/types.hpp"

namespace sculptor {

    class Material;
    class Shape;
    
    class MaterialInstance {
    public:

        MaterialInstance(Material* material, Shape* shape) : material(material), shape(shape), scriptResult(Ok(lang::ScriptParse{})) {};
        static std::unique_ptr<MaterialInstance> create(Material* material, Shape* shape);    
        
        void setSource(string source);
        void removeObjects();
        void evaluate();
        void rebuild();
        
        Material* material;

        lang::ScriptResult scriptResult;
        vector<Ref<GameObject>> objects;

    private:
        
        Shape* shape;       
        ListenerHandle materialEditedListener;              
    };



}