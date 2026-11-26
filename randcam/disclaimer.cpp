// Copyright (c) Oliver Lau <ola@heise.de>, Heise Medien GmbH & Co. KG
// All rights reserved.


#include <iostream>
#include "globals.h"


void usage(void)
{
    std::cout << "Aufruf: randcam [Optionen]" << std::endl
        << std::endl
        << "Optionen:" << std::endl
        << "  --out Dateiname" << std::endl
        << "  -o Dateiname" << std::endl
        << "     Zufallszahlen nach 'Dateiname' schreiben (Vorgabe: YYYMMDD-hhmmss-randcam.dat)" << std::endl
        << "  --append" << std::endl
        << "     Zufallszahlen an existierende Datei anh�ngen (funktioniert nur mit der Option -o)" << std::endl
        << std::endl
        << "  --cam x" << std::endl
        << "     Kamera x w�hlen (x = 0..1)" << std::endl
        << std::endl
        << "  --raw" << std::endl
        << "     von der Kamera gelieferte Rohdaten in Datei schreiben (YYYMMDD-hhmmss-raw.dat)" << std::endl
        << std::endl
        << "  --video" << std::endl
        << "     Bilder als DivX-Video in Datei schreiben (YYYMMDD-hhmmss.avi)" << std::endl
        << std::endl
        << "  --width w" << std::endl
        << "  -x w" << std::endl
        << "     Breite des Webcam-Bildes in Pixel vorgeben (Vorgabe: " << DefaultWidth << ")" << std::endl
        << std::endl
        << "  --height h" << std::endl
        << "  -y h" << std::endl
        << "     H�he des Webcam-Bildes in Pixel vorgeben (Vorgabe: " << DefaultHeight << ")" << std::endl
        << std::endl
        << "  --fps fps" << std::endl
        << "     gew�nschte Anzahl der Bilder pro Sekunde (Vorgabe: " << DefaultFPS << ")" << std::endl
        << std::endl
        << "  --alpha x" << std::endl
        << "     Koeffizient f�r Bitrate (x = 0.01 .. 100)" << std::endl
        << std::endl
        << "  --adaptive" << std::endl
        << "     automatische Bitratenanpassung" << std::endl
        << std::endl
        << "  -n x" << std::endl
        << "     n Hashes pro Bild erzeugen (Vorgabe: " << DefaultHashesPerFrame << "); schaltet automatische Bitratenanpassung ab" << std::endl
        << std::endl
        << "  --quiet" << std::endl
        << "  -q" << std::endl
        << "     keine Informationen �ber Verarbeitungsschritte ausgeben" << std::endl
        << std::endl
        << "  --verbose" << std::endl
        << "  -v" << std::endl
        << "     mehr Informationen �ber Verarbeitungsschritte ausgeben" << std::endl
        << std::endl;
}



void disclaimer(void)
{
    std::cout << "randcam " << VERSION << " - Zufallszahlen aus Webcam-Bildern generieren." << std::endl
        << std::endl
        << "Diese Software wurde zu Lehr- und Demonstrationszwecken erstellt." << std::endl
        << "Alle Ausgaben ohne Gewähr." << std::endl
        << std::endl;
}
