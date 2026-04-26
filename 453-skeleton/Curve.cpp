#include "Curve.h"

void Curve::initialize(){
    points= {
        {0.f,0.f,0.f},
        {0.5f,-0.5f,0.f},
        {0.f,-0.5f,0.f},
    };
    subdivisions = 2;
    shouldUpdate = true;
};

glm::vec3 Curve::casteljauPoint(int j, int d, float t) { 
    if (d==0){ return points[j]; }
    glm::vec3 p1 = casteljauPoint(j,d-1,t);
    glm::vec3 p2 = casteljauPoint(j+1,d-1,t);
   
    return (1.f-t) * p1 + t * p2;
}

std::vector<glm::vec3> Curve::casteljau(float step){
    int n = points.size();
    std::vector<glm::vec3> out;
    for ( float t = 0.f; t <= 1.f; t+= step){
        out.push_back(casteljauPoint(0,n-1,t));
    }
    out.push_back(casteljauPoint(0,n-1,1.f));
    return out;
}

std::vector<glm::vec3> Curve::bspline2(std::vector<glm::vec3> in, int d){
    int n = in.size();
    if (d == 0 || n<2) return in;

    std::vector<glm::vec3> out;
    out.push_back(in[0]);
    out.push_back((in[0]+in[1])/2.f);

    for (int i = 1; i < n-2; i++){
        glm::vec3 p1 = ( 3.f*in[i] + in[i+1]) / 4.f;
        glm::vec3 p2 = ( 3.f*in[i+1] + in[i]) / 4.f;
        out.push_back(p1);
        out.push_back(p2);
    }

    out.push_back((in[n-1]+in[n-2])/2.f);
    out.push_back(in[n-1]);

    return bspline2(out, d-1);
}

std::vector<glm::vec3> Curve::bspline3(std::vector<glm::vec3> in, int d){
    int n = in.size();
    if (d == 0 || n<4) return in;

    std::vector<glm::vec3> out;
    out.push_back(in[0]);
    out.push_back((in[0]+in[1])/2.f);

    for (int i = 1; i < n-1; i++){
        glm::vec3 p1 = (in[i-1] + 6.f*in[i] + in[i+1]) / 8.f;
        glm::vec3 p2 = (in[i] + in[i+1]) / 2.f;
        out.push_back(p1);
        out.push_back(p2);
    }

    out.push_back(in[n-1]);

    return bspline3(out, d-1);
}

//input, subdivisions, amplitude, decay
std::vector<glm::vec3> Curve::noisySubdivide(std::vector<glm::vec3> in, int d, float amplitude, float base){
    int n = in.size();
    if (d==0|| n<=1){return in;}

    std::vector<glm::vec3> out;
    for(int i=0; i< n-1; i++){
        glm::vec3 p1 = in[i];
        glm::vec3 p2 = in[i+1];
        //midpoint
        glm::vec3 p3 = (p1+p2)/2.f;

        //pseudorandom float  in -1,1; takes the fractional part of a vector determined by an unpredictable dot product
        float r = glm::sin(glm::dot(p1 + p2, glm::vec3(123.4f, 321.0f, 67.67f)));

        // uses r to determine how much to affect the intermediate vector
        float y = glm::pow(base, d)*amplitude;

        glm::vec3 p(p3.x,p3.y+y*r, p3.z);

        out.push_back(p1);
        out.push_back(p);
    }
    out.push_back(in[n-1]);

    return noisySubdivide(out,d-1,amplitude,base);
};



// methods for adding/moving/deleting points
void Curve::rightClick(glm::vec3 click) {
    shouldUpdate=true;
    for (auto it = points.begin(); it != points.end(); ++it) {
        if (glm::length(*it - click) < 0.1f && points.size()>1) {
            points.erase(it);
            return;
        }
    }
}

void Curve::leftClick(glm::vec3 click){
    shouldUpdate = true;
    for (glm::vec3& point:points){
        if (glm::length(point-click)<0.1f){
            point = glm::vec3(click);
            return;
        }
    }
    points.push_back(click);
}

void Curve::generateRevolutionGeometry(){
    int rings =subdivisions;

    rings = 5*subdivisions+1;

    float step = 2.f * M_PI / rings;
    if (!shouldUpdate){
        //return;
    }

    surface_cpu.verts.clear();
    surface_cpu.cols.clear();

    for ( int i = 0; i < rings; i++){
        for ( int j = 0; j < line_cpu.verts.size()-1; j++){
            glm::vec3 c0 = line_cpu.verts[j];
            glm::vec3 c1 = line_cpu.verts[j+1];

            glm::vec3 p0(c0.x * cos(step*i), c0.y ,c0.x*sin(step*i));
            glm::vec3 p1(c0.x * cos(step*(i+1)), c0.y ,c0.x*sin(step*(i+1)));
            glm::vec3 p2(c1.x * cos(step*i), c1.y ,c1.x*sin(step*i));
            glm::vec3 p3(c1.x * cos(step*(i+1)), c1.y ,c1.x*sin(step*(i+1)));

            surface_cpu.verts.push_back(p0);
            surface_cpu.verts.push_back(p1);
            surface_cpu.verts.push_back(p3);
            surface_cpu.verts.push_back(p1);
            surface_cpu.verts.push_back(p2);
            surface_cpu.verts.push_back(p3);

            glm::vec3 blu(0x45/255.f, 0x85/255.f, 0x88/255.f);  // #458488
            glm::vec3 prp(0xb1/255.f, 0x62/255.f, 0x86/255.f);  // #b16286

            float t = (float)i/rings;
            glm::vec3 color = t*blu + (1-t)*prp;

            if (!colorful){
                color = glm::vec3(0xEB/255.f, 0xDB/255.f, 0xB2/255.f);  // #EBDBB2
            }

            for ( int i = 0; i < 6; i++){
                surface_cpu.cols.push_back(color);
            }
        }
    }
}

//std::vector<glm::vec3> Curve::getPoints(){ return points; }
void Curve::generateGeometry(){
    if (shouldUpdate){
        point_cpu.verts = points;
        point_cpu.cols = std::vector<glm::vec3>(point_cpu.verts.size(), point_colour);
        if (curveType==BEZIER){
            line_cpu.verts = casteljau(1.f/(subdivisions*5));
            line_cpu.cols = std::vector<glm::vec3>(line_cpu.verts.size(), line_colour);
        }

        if (curveType==BSPLINE){
            line_cpu.verts = bspline2(points,subdivisions);
            line_cpu.cols = std::vector<glm::vec3>(line_cpu.verts.size(), line_colour);
        }

        shouldUpdate=false;
    }
}

void Curve::render(ShaderProgram& shader, int type){
    if (type==1||type==2){
        //upload to cpu
        line_gpu.setVerts(line_cpu.verts);
        line_gpu.setCols(line_cpu.cols);

        //Render curve connecting control points
        line_gpu.bind();
        glDrawArrays(GL_LINE_STRIP, 0, line_cpu.verts.size());
    }

    if (type==3){
        surface_gpu.setVerts(surface_cpu.verts);
        surface_gpu.setCols(surface_cpu.cols);
        surface_gpu.bind();
        glDrawArrays(GL_LINES, 0, surface_cpu.verts.size());
    }

    if (type<=2 && showControl){
        CPU_Geometry control_cpu;
        control_cpu.verts = points;
        control_cpu.cols = std::vector<glm::vec3>(control_cpu.verts.size(), control_colour);
        GPU_Geometry control_gpu;
        control_gpu.setVerts(control_cpu.verts);
        control_gpu.setCols(control_cpu.cols);

        control_gpu.bind();
        glDrawArrays(GL_LINE_STRIP, 0, control_cpu.verts.size());

        //Render control points - should only happen in curve editor
        point_gpu.setVerts(point_cpu.verts);
        point_gpu.setCols(point_cpu.cols);

        point_gpu.bind();
        glPointSize(15.f);
        glDrawArrays(GL_POINTS, 0, point_cpu.verts.size());
    }
}

void Curve::setSubdivisions(int s){
    subdivisions = s;
    shouldUpdate=true;
};

int Curve::getSubdivisions(){
    return subdivisions;
}

// compute centroid of all control points
glm::vec3 Curve::getCentroid(){
    int n = points.size();
    glm::vec3 sum(0.f);

    for (glm::vec3 p:points){
        sum +=p;
    }

    return sum*(1.f/n);
};

void Curve::swapType(){
    if (curveType==1){
        curveType=0;
    } else{
        curveType = 1;
    }
    shouldUpdate = true;
}

void Curve::toggleControlLines(){
    showControl = !showControl; 
    shouldUpdate = true;
};
