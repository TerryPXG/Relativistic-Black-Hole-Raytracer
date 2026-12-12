#define SFML_STATIC
#include <omp.h>
#include <iostream>
#include <cmath>
#include <chrono>
#include <thread>
#include <vector>
#include <SFML/Graphics.hpp>

using namespace std;

struct vectors {
    double x;
    double y;
    double z;
};

struct photon {
    vectors position;
    vectors velocity;
};

vectors crossProduct(vectors v1, vectors v2) {
    vectors res;
    res.x = v1.y * v2.z - v1.z * v2.y;
    res.y = v1.z * v2.x - v1.x * v2.z; 
    res.z = v1.x * v2.y - v1.y * v2.x;
    return res;
}

double magnitude(vectors v) {
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

int tracePhoton(vectors camPos, vectors dir, double time) {
    double dt = 0.4; 
    double mass = 5.0; 
    double G = 1.0;
    double c = 1.0;
    double eventHorizon = (2 * G * mass) / (c * c); 

    photon photon1;
    photon1.position = camPos;
    photon1.velocity = dir;

    double oldZ = photon1.position.z;

    for (int i = 0; i <900; i++) { 
        double r = magnitude(photon1.position);

        if (r <= eventHorizon * 1.22) {
            return 0; 
        }
        if (r > 120.0) { 
            break; 
        }

        if ((oldZ > 0 && photon1.position.z <= 0) || (oldZ < 0 && photon1.position.z >= 0)) {
            if (r >= 11.0 && r <= 36.0) { 
                double angle = atan2(photon1.position.y, photon1.position.x);
                double movement = sin(r * 0.8 - angle * 2.0 + time * 4.0);

                if (r < 15.0) {  
                    if (movement > -0.2) return 2;
                    else return 3;
                }
                else if (r < 20.0) { 
                    if (movement > 0.0) return 3;
                    else return 4;
                }
                else if (r < 28.0) {
                    if (movement > 0.2) return 4;
                    else return 5;
                }
                else {        
                    if (movement > 0.4) return 5;
                    else return 6;
                }
            }
        }
        
        oldZ = photon1.position.z;

        vectors angularMomentum = crossProduct(photon1.position, photon1.velocity);
        double L = magnitude(angularMomentum);
        double a = (G * mass) / (r * r) + (3 * G * mass * L * L) / (c * c * r * r * r * r);

        vectors toCenter = {-photon1.position.x / r, -photon1.position.y / r, -photon1.position.z / r};
        vectors acceleration = {toCenter.x * a, toCenter.y * a, toCenter.z * a};

        photon1.position.x += photon1.velocity.x * dt;
        photon1.position.y += photon1.velocity.y * dt;
        photon1.position.z += photon1.velocity.z * dt;

        photon1.velocity.x += acceleration.x * dt;
        photon1.velocity.y += acceleration.y * dt;
        photon1.velocity.z += acceleration.z * dt;

        double currentSpeed = magnitude(photon1.velocity);
        if(currentSpeed > 0) {
            photon1.velocity.x /= currentSpeed;
            photon1.velocity.y /= currentSpeed;
            photon1.velocity.z /= currentSpeed;
        }
    } 
    
    return 1; 
}

int main() {
    const unsigned int width = 800; 
    const unsigned int height =600;  
    double time = 0.0; 

  
    sf::RenderWindow window(sf::VideoMode({width, height}), "Gargantua Simulation - SFML 3");
    window.setFramerateLimit(60);

    vector<uint8_t> pixels(static_cast<size_t>(width) * height * 4, 0);

    sf::Texture texture;
    if (!texture.resize({width, height})) return -1; 
    sf::Sprite sprite(texture);

    vectors camPos = {-110.0,0.0,-40};
    vectors forward = {-camPos.x, -camPos.y, -camPos.z};
    double fLen = magnitude(forward);
    forward.x /= fLen; forward.y /= fLen; forward.z /= fLen;

    vectors worldUp = {0.0, 0.0, 1.0};
    vectors right = crossProduct(forward, worldUp);
    double rLen = magnitude(right);
    if (rLen > 0) { right.x /= rLen; right.y /= rLen; right.z /= rLen; }
    vectors up = crossProduct(right, forward);

    while (window.isOpen()) {
        
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        #pragma omp parallel for
        for (unsigned int i = 0; i < height; i++) {
            for (unsigned int j = 0; j < width; j++) {
                
                double screenX = (int(j) - int(width) / 2.0) * 0.0025;
                double screenY = (int(i) - int(height) / 2.0) * 0.0025;

                vectors dir = {
                    forward.x + screenX * right.x + screenY * up.x,
                    forward.y + screenX * right.y + screenY * up.y,
                    forward.z + screenX * right.z + screenY * up.z
                };
                
                double len = magnitude(dir);
                dir.x /= len; dir.y /= len; dir.z /= len;

                int result = tracePhoton(camPos, dir, time);
                int index = (i * width + j) * 4;

                switch (result) {
                    case 0: 
                        pixels[index]     = 0;   
                        pixels[index + 1] = 0;   
                        pixels[index + 2] = 0;   
                        break;
                    case 2: 
                        pixels[index]     = 255; 
                        pixels[index + 1] = 240; 
                        pixels[index + 2] = 200; 
                        break; 
                    case 3: 
                        pixels[index]     = 255; 
                        pixels[index + 1] = 140; 
                        pixels[index + 2] = 0;   
                        break; 
                    case 4: 
                        pixels[index]     = 230; 
                        pixels[index + 1] = 90;  
                        pixels[index + 2] = 0;   
                        break; 
                    case 5: 
                        pixels[index]     = 180; 
                        pixels[index + 1] = 40;  
                        pixels[index + 2] = 0;   
                        break;
                    case 6: 
                        pixels[index]     = 90;  
                        pixels[index + 1] = 10;  
                        pixels[index + 2] = 0;   
                        break;
                    default: 
                        pixels[index]     = 10;  
                        pixels[index + 1] = 10;  
                        pixels[index + 2] = 15;  
                        break;
                }
                pixels[index + 3] = 255; 
            }
        }

        texture.update(pixels.data());
        window.clear();
        window.draw(sprite);
        window.display();

        time += 0.1; 
    }

    return 0;
}
