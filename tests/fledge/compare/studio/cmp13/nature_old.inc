                    const float3 tip{x+dx,y,z+dz};
                    if(dx||dz){
                        renderer_.line({x,y,z},tip,color);
                        renderer_.line(tip,{tip.x-.28f*dx-.15f*dz,y,tip.z-.28f*dz+.15f*dx},color);
                        renderer_.line(tip,{tip.x-.28f*dx+.15f*dz,y,tip.z-.28f*dz-.15f*dx},color);
                    }else{
                        for(int i=0;i<8;++i){
                            const float a=i*.78539816f,b=(i+1)*.78539816f;
                            renderer_.line({x+.5f*std::cos(a),y,z+.5f*std::sin(a)},{x+.5f*std::cos(b),y,z+.5f*std::sin(b)},color);
                        }
                    }
