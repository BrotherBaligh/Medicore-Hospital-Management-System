//#include <SFML/Graphics.hpp>
//#include <SFML/Window.hpp>
//#include <iostream>
//using namespace std;
//using namespace sf;
//
//#define SCREEN_WIDTH 1280
//#define SCREEN_HEIGHT 1080
//
//int main() {
//	RenderWindow window(VideoMode({ SCREEN_WIDTH, SCREEN_HEIGHT }), "Tower Defense Game V1");
//	window.setFramerateLimit(60);
//	
//	RectangleShape testTower({ 50.f, 50.f });
//	testTower.setFillColor(Color::Blue);
//	testTower.setPosition({ 720.f, 540.f });
//
//	while (window.isOpen()) {
//		while (const optional event = window.pollEvent()) {
//			if (event->is<Event::Closed>()) {
//				window.close();
//			}
//			if (const auto* mouseClick = event->getIf<Event::MouseButtonPressed>()) {
//				if (mouseClick->button == Mouse::Button::Left) {
//					cout << "skibidie" << endl; //wthelly
//				}
//			}
//		}
//
//		window.clear();
//		window.draw(testTower);
//		window.display();
//	}
//}