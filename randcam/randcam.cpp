// Copyright (c) Oliver Lau <ola@heise.de>, Heise Medien GmbH & Co. KG
// All rights reserved.

#include <cstdlib>
#include <cstdint>
#include <climits>
#include <ctime>
#include <string>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <limits>

#include <fstream>
#include <vector>
#include <cmath>

#include <sys/types.h>

#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/highgui.hpp>

#include <getopt.h>

#include "globals.h"
#include "Masher.h"


enum _long_options {
    SELECT_HELP = 1,
    SELECT_VERBOSE,
    SELECT_QUIET,
    SELECT_ADAPTIVE,
    SELECT_ALPHA,
    SELECT_CAMERA,
    SELECT_WIDTH,
    SELECT_HEIGHT,
    SELECT_FPS,
    SELECT_OUTPUTFILE,
    SELECT_APPEND,
    SELECT_VIDEOFILE,
    SELECT_RAW,
    SELECT_MAXMBYTECOUNT
};

static struct option long_options[] = {
    { "out",            required_argument, 0, SELECT_OUTPUTFILE },
    { "append",               no_argument, 0, SELECT_APPEND },
    { "cam",            required_argument, 0, SELECT_CAMERA },
    { "width",          required_argument, 0, SELECT_WIDTH },
    { "height",         required_argument, 0, SELECT_HEIGHT },
    { "fps",            required_argument, 0, SELECT_FPS },
    { "alpha",          required_argument, 0, SELECT_ALPHA },
    { "raw",                  no_argument, 0, SELECT_RAW },
    { "video",                no_argument, 0, SELECT_VIDEOFILE },
    { "max",            required_argument, 0, SELECT_MAXMBYTECOUNT },
    { "adaptive",             no_argument, 0, SELECT_ADAPTIVE },
    { "quiet",                no_argument, 0, SELECT_QUIET },
    { "verbose",              no_argument, 0, SELECT_VERBOSE },
    { NULL,                             0, 0, 0 },
};

const char* WindowName = "randcam";
int verbose = 0;
int camNum = 0;
bool quiet = false;
char* outputFilename;
char outputVideoFilename[100];
char outputRawFilename[100];
bool grabVideo = false;
int hashesPerFrame = DefaultHashesPerFrame;
int64_t maxByteCount = LLONG_MAX;
int preferredWidth = DefaultWidth;
int preferredHeight = DefaultHeight;
int preferredFPS = DefaultFPS;
bool doAppend = false;
bool grabRawData = false;
bool adaptive = false;
double alpha = 1.0;
int gain = 70;

typedef enum _which_image_t {
    IMAGE_DIFFERENCE,
    IMAGE_RAW
} which_image_t;

which_image_t whichImage = IMAGE_DIFFERENCE;


int main(int argc, char* argv[])
{
    time_t _t;
    time(&_t);
    struct tm* t = gmtime(&_t);

    for (;;) {
        int option_index = 0;
        int c = getopt_long(argc, argv, "h?vqn:o:x:y:", long_options, &option_index);
        if (c == -1)
            break;
        switch (c)
        {
        case SELECT_VIDEOFILE:
            grabVideo = true;
            break;
        case SELECT_CAMERA:
            if (optarg != NULL)
                camNum = atoi(optarg);
            break;
        case SELECT_APPEND:
            doAppend = true;
            break;
        case SELECT_WIDTH:
            // fall-through
        case 'x':
            if (optarg != NULL)
                preferredWidth = atoi(optarg);
            break;
        case SELECT_HEIGHT:
            // fall-through
        case 'y':
            if (optarg != NULL)
                preferredHeight = atoi(optarg);
            break;
        case 'n':
            if (optarg != NULL)
                hashesPerFrame = atoi(optarg);
            if (hashesPerFrame < 1)
                hashesPerFrame = 1;
            adaptive = false;
            break;
        case SELECT_RAW:
            grabRawData = true;
            strftime(outputRawFilename, 99, "%Y%m%d-%H%M%S-raw.dat", t);
            break;
        case SELECT_FPS:
            if (optarg != NULL)
                preferredFPS = atoi(optarg);
            break;
        case SELECT_MAXMBYTECOUNT:
            if (optarg != NULL)
                maxByteCount = (int64_t) atoi(optarg) * 1048576LL;
            break;
        case SELECT_ALPHA:
            alpha = atof(optarg);
            break;
        case SELECT_ADAPTIVE:
            adaptive = true;
            break;
        case SELECT_OUTPUTFILE:
            // fall-through
        case 'o':
            outputFilename = optarg;
            break;
        case 'h':
            // fall-through
        case '?':
            // fall-through
        case SELECT_HELP:
            usage();
            return 0;
            break;
        case SELECT_VERBOSE:
            // fall-through
        case 'v':
            ++verbose;
            break;
        case SELECT_QUIET:
            // fall-through
        case 'q':
            quiet = true;
            break;
        default:
            break;
        }
    }

    if (!quiet)
        disclaimer();

    if (outputFilename == NULL)
    {
        outputFilename = new char[100];
        strftime(outputFilename, 99, "%Y%m%d-%H%M%S-randcam.dat", t);
    }

    cv::namedWindow(WindowName, cv::WINDOW_AUTOSIZE);

    if (!quiet)
        std::cout << "Initialisierung der Webcam " << camNum << " .. " << std::flush;

    cv::VideoCapture capture(camNum);
    capture.set(cv::CAP_PROP_FRAME_WIDTH, preferredWidth);
    capture.set(cv::CAP_PROP_FRAME_HEIGHT, preferredHeight);
    capture.set(cv::CAP_PROP_FPS, preferredFPS);
    cv::Mat probe;
    if (!capture.isOpened() || !capture.read(probe))
    {
        std::cerr << "FEHLER: Einlesen von Bildern nicht möglich. Keine Kamera angeschlossen?" << std::endl;
        exit(EXIT_FAILURE);
    }

    std::ofstream fs(outputFilename, (doAppend
                                      ? (std::ios::binary | std::ios::out | std::ios::app | std::ios::ate)
                                      : (std::ios::binary | std::ios::out)));
    if (!fs.is_open() || fs.fail())
    {
        std::cerr << "FEHLER: Öffnen der Zufallszahlendatei '" << outputFilename << "' fehlgeschlagen." << std::endl;
        exit(EXIT_FAILURE);
    }

    std::ofstream raw;
    if (grabRawData)
    {
        raw.open(outputRawFilename, (doAppend
                                     ? (std::ios::binary | std::ios::out | std::ios::app | std::ios::ate)
                                     : (std::ios::binary | std::ios::out)));
        if (!raw.is_open() || raw.fail())
        {
            std::cerr << "FEHLER: Öffnen der Rohdatendatei '" << outputRawFilename << "' fehlgeschlagen." << std::endl;
            exit(EXIT_FAILURE);
        }
    }

    int64_t frameCount = 0;
    int64_t byteCount = (int64_t) fs.tellp();

    cv::Mat img1 = probe;
    int width = img1.cols;
    int height = img1.rows;
    size_t imgSize = img1.step[0] * (size_t) height;
    cv::Mat img2 = img1.clone();
    if (!quiet)
    {
        std::cout << std::endl
                  << "Breite         : " << width << std::endl
                  << "Höhe           : " << height << std::endl
                  << "Bits pro Kanal : " << (img1.elemSize1() * 8) << std::endl
                  << "Kanäle         : " << img1.channels() << std::endl
                  << std::endl;
        std::cout << (doAppend? "Anhängen" : "Schreiben") << " der Zufallsbytes " << (doAppend? "an" : "in") << " Datei '" << outputFilename << "'."
                  << std::endl;
    }

    cv::VideoWriter vw;
    if (grabVideo)
    {
        strftime(outputVideoFilename, 99, "%Y%m%d-%H%M%S-randcam.avi", t);
        vw.open(outputVideoFilename, cv::VideoWriter::fourcc('D', 'I', 'V', 'X'), 16.67, cv::Size(width, height), true);
        if (vw.isOpened())
            std::cout << "Schreiben des Videos in '" << outputVideoFilename << "'." << std::endl;
        else
            std::cout << "ACHTUNG: Erzeugen des Video-Writers fehlgeschlagen." << std::endl;
    }

    if (!quiet)
        std::cout << std::endl;

    cv::Mat img(height, width, img1.type());
    Masher masher(img.data, imgSize);

    int64_t ticks0 = cv::getTickCount();
    const double tickFrequency = cv::getTickFrequency();
    for (int key = -1; (key != 'q') && (byteCount < maxByteCount); key = cv::waitKey(20))
    {
        switch (key)
        {
        case 'd':
            whichImage = IMAGE_DIFFERENCE;
            break;
        case 'r':
            whichImage = IMAGE_RAW;
            break;
        case '+':
            gain += 10;
            break;
        case '-':
            gain -= 10;
            break;
        default:
            break;
        }
        if (!capture.read(img1))
            break;
        ++frameCount;

        cv::subtract(img2, img1, img);

        if (raw.is_open())
            raw.write(reinterpret_cast<const char*>(img.data), imgSize);
        if (vw.isOpened())
            vw.write(img);

        double ent = entropy(img.data, imgSize);
        if (adaptive)
            hashesPerFrame = (int) sqrt(alpha * ent * imgSize / Masher::HashSize);
        if (hashesPerFrame > 0)
        {
            size_t rem = hashesPerFrame % 6;
            if (rem != 1 && rem != 5)
                hashesPerFrame -= rem-1;
            masher.mash(hashesPerFrame);
            fs.write((const char*) masher.rng(), masher.size());
            byteCount += masher.size();
        }

        switch (whichImage)
        {
        case IMAGE_DIFFERENCE:
            cv::add(img, cv::Scalar(gain, gain, gain), img); // Helligkeit anheben
            break;
        default:
            img1.copyTo(img);
            break;
        }

        cv::imshow(WindowName, img);

        if (!quiet)
        {
            double elapsedSeconds = (double) (cv::getTickCount() - ticks0) / tickFrequency;
            std::cout
                << "Total: "
                << std::dec << std::setprecision(3) << std::setfill(' ') << std::right
                << std::setw(5) << (elapsedSeconds > 0.0 ? frameCount / elapsedSeconds : 0.0) << " fps "
                << std::setw(11) << byteCount << " Bytes ("
                << std::setw(3) << (100 * byteCount / maxByteCount) << "%) "
                << std::setw(10) << std::setprecision(7) << ent << " "
                << std::setw(6) << hashesPerFrame << "    "
                << std::flush
                << "\r";
        }
        img1.copyTo(img2);
    }
    fs.close();

    double totalSeconds = (double) (cv::getTickCount() - ticks0) / tickFrequency;
    std::cout << std::endl << std::endl
        << "Laufzeit: " << std::setprecision(4) << totalSeconds << " Sekunden"
        << std::endl
        << "Datenrate: " << std::setprecision(4) << ((double) byteCount / totalSeconds / 1024) << " KByte/s"
        << std::endl;

    if (!quiet)
        std::cout << std::endl;
    if (raw.is_open())
        raw.close();
    return EXIT_SUCCESS;
}
