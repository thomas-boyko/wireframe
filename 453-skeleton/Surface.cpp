#include "Surface.h"

void Surface::initialize(int rows, int cols){
    cg.pts.clear();
    cg.uCount = cols;
    cg.vCount =rows;
    for (int i = 0; i < rows;i++){
        for (int j = 0; j < cols;j++){

            float x = i*2.f/rows-1.f;
            float y = j*2.f/cols-1.f;

            float r = 0.5f-(float)rand()/(2.f*RAND_MAX);

            cg.pts.push_back(glm::vec3(x,r,y));
        }
    }
};

void Surface::generateTensorGeometry(){
    glm::vec3 blu(0x45/255.f, 0x85/255.f, 0x88/255.f);  // #458488
    glm::vec3 prp(0xb1/255.f, 0x62/255.f, 0x86/255.f);  // #b16286
    cgeom.verts.clear();
    cgeom.cols.clear();
    for (int u = 0; u<rg.uCount-1;u++){
        for (int v = 0; v<rg.vCount-1;v++){

            cgeom.verts.push_back(rg.at(u,v));
            cgeom.verts.push_back(rg.at(u,v+1));
            cgeom.verts.push_back(rg.at(u,v));
            cgeom.verts.push_back(rg.at(u+1,v));

            float t= 2.f*rg.at(u,v).y;

            // blend colors nicely
            glm::vec3 color = t*blu + (1-t)*prp;
            if (!colorful){
                color = glm::vec3(0xEB/255.f, 0xDB/255.f, 0xB2/255.f);  // #EBDBB2
            }

            // pushback colors
            for(int j =0; j<4 ;j++){
                cgeom.cols.push_back(color);
            }

        }
    }

    // last column 
    for (int u = 0; u < rg.uCount-1; u++) {
        cgeom.verts.push_back(rg.at(u,   rg.vCount-1));
        cgeom.verts.push_back(rg.at(u+1, rg.vCount-1));

        float t= 2.f*rg.at(u,rg.vCount-1).y;
        // blend colors nicely
        glm::vec3 color = t*blu + (1-t)*prp;
        if (!colorful){
            color = glm::vec3(0xEB/255.f, 0xDB/255.f, 0xB2/255.f);  // #EBDBB2
        }
        cgeom.cols.push_back(color);
        cgeom.cols.push_back(color);
    }

    // last row 
    for (int v = 0; v < rg.vCount-1; v++) { 
        cgeom.verts.push_back(rg.at(rg.uCount-1, v));
        cgeom.verts.push_back(rg.at(rg.uCount-1, v+1));

        float t= 2.f*rg.at(rg.uCount-1,v).y;
        // blend colors nicely
        glm::vec3 color = t*blu + (1-t)*prp;
        if (!colorful){
            color = glm::vec3(0xEB/255.f, 0xDB/255.f, 0xB2/255.f);  // #EBDBB2
        }

        cgeom.cols.push_back(color);
        cgeom.cols.push_back(color);
    }
};
void Surface::subdivide(int d){
    if (d==0){ rg = cg; return; }

    // a collection of curves, each of which is changing along the u direction
    std::vector<Curve> uCurves;
    // there should be one curve for each v-point
    uCurves.resize(cg.vCount);
    rg.pts.clear();

    for(int v = 0; v<cg.vCount; v++){
        //init each as 0
        uCurves[v].points = {};
        //iterate along the curve
        for ( int u = 0; u< cg.uCount; u++){
            uCurves[v].points.push_back(cg.at(u,v));
        }
        // set this curve to its quadratic bspline
        uCurves[v].points = uCurves[v].bspline2(uCurves[v].points,d);
    }

    // collectio of curves, each changinga long the v direction
    std::vector <Curve> vCurves;
    //how many uCurves are tehre?
    int newU= uCurves[0].points.size();
    vCurves.resize(newU);

    // for each v-curve, move along u dir
    for (int u = 0; u<newU;u++){
        vCurves[u].points.clear();
        // for each point in said v curve
        for (int v =0; v<cg.vCount;v++){
            // push back into said vcruve
            vCurves[u].points.push_back(uCurves[v].points[u]);
        }
        vCurves[u].points = vCurves[u].bspline3(vCurves[u].points, d);  // missing!
    }

    int newV = (int)vCurves[0].points.size();
    for(int v = 0; v < newV; v++){
        for(int u = 0; u < newU; u++){
            rg.pts.push_back(vCurves[u].points[v]);
        }
    }

    rg.uCount = newU;
    rg.vCount = newV;
}

void Surface::subdivideNoise(int d, float a, float b){
    // a collection of curves, each of which is changing along the u direction
    std::vector<Curve> uCurves;
    // there should be one curve for each v-point
    uCurves.resize(cg.vCount);
    rg.pts.clear();

    for(int v = 0; v<cg.vCount; v++){
        //init each as 0
        uCurves[v].points = {};
        //iterate along the curve
        for ( int u = 0; u< cg.uCount; u++){
            uCurves[v].points.push_back(cg.at(u,v));
        }
        // set this curve to its quadratic bspline
        uCurves[v].points = uCurves[v].noisySubdivide(uCurves[v].points,d,a,b);
    }

    // collectio of curves, each changinga long the v direction
    std::vector <Curve> vCurves;
    //how many uCurves are tehre?
    int newU= uCurves[0].points.size();
    vCurves.resize(newU);

    // for each v-curve, move along u dir
    for (int u = 0; u<newU;u++){
        vCurves[u].points.clear();
        // for each point in said v curve
        for (int v =0; v<cg.vCount;v++){
            // push back into said vcruve
            vCurves[u].points.push_back(uCurves[v].points[u]);
        }
        vCurves[u].points = vCurves[u].noisySubdivide(vCurves[u].points, d,a,b);  
    }

    int newV = (int)vCurves[0].points.size();
    for(int v = 0; v < newV; v++){
        for(int u = 0; u < newU; u++){
            rg.pts.push_back(vCurves[u].points[v]);
        }
    }

    rg.uCount = newU;
    rg.vCount = newV;
};

void Surface::render(){
    ggeom.setVerts(cgeom.verts);
    ggeom.setCols(cgeom.cols);
    ggeom.bind();
    glDrawArrays(GL_LINES, 0, cgeom.verts.size());
}

