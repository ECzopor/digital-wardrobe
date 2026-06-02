# DIGITAL WARDROBE

I made a Desktop app that will help me organize my clothes:] Project for educational purposes. But also FUN. 

## MAIN FEATURES:
* **Smart Wardrobe Organizer** – Neatly catalog your clothes into three categories: *Tops*, *Pants*, and *Accessories*.
* **Live Weather Integration** – Get real-time, 3-hour interval weather forecasts to effortlessly plan your outfit according to the upcoming conditions.
* **Washing Planner** – Plan ahead and stay on top of your laundry by managing a dedicated, built-in *Wash List*.
* **Favorite Outfits Collection** – Save your best look combinations and automatically sort them by season (*Spring, Summer, Autumn, Winter*) for quick access.

## BUILT WITH:
* **C++** (Core logic)
* **Qt Framework** (UI & Network requests)
* **OpenWeatherMap API** (Live weather forecast data)

## HOW TO SET IT UP:
1) Make sure you have **Qt Creator** and a **C++ compiler** installed on your machine.
2) Clone the repository
```bash
git clone [https://github.com/yourusername/digital-wardrobe.git](https://github.com/yourusername/digital-wardrobe.git)
cd digital-wardrobe
```
3) Go to [OpenWeatherMap](https://openweathermap.org/) and grab a free API key.
4) In your build directory (where the compiled executable will run), create a file named config.ini like so:
* Make your own config.ini file and make it like so:
 ```
  [API]
  WeatherKey=<your_key>

  [CITY]
  ZipCode=<your_zip_code>
  CountryCode=<your_country_code>
 ```
5) BUild and run:]
