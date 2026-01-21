#include <jni.h>
#include <vector>
#include <complex>
#include <opencv2/opencv.hpp>
#include <iomanip>
#include <sstream>

using namespace std;
using namespace cv;

// PATRONES CALIBRADOS CON TUS CAPTURAS REALES
vector<float> patronCirculo   = {2.16f, 0.52f, 0.10f};
vector<float> patronTriangulo = {2.56f, 2.79f, 0.92f};
vector<float> patronCuadrado  = {0.44f, 0.47f, 1.02f};

float calcularDistancia(vector<float> a, vector<float> b) {
    float suma = 0;
    for(size_t i = 0; i < a.size(); i++)
        suma += pow(a[i] - b[i], 2);
    return sqrt(suma);
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_practica3_MainActivity_clasificarDibujo(JNIEnv* env, jobject thiz, jlong addrInput) {
    Mat& img = *(Mat*)addrInput;
    Mat gray, bin;

    cvtColor(img, gray, COLOR_BGR2GRAY);
    threshold(gray, bin, 200, 255, THRESH_BINARY_INV);

    vector<vector<Point>> conts;
    findContours(bin, conts, RETR_EXTERNAL, CHAIN_APPROX_NONE);

    if (conts.empty() || conts[0].size() < 10) return env->NewStringUTF("Dibuja algo más grande");

    // Suavizado para eliminar ruido del trazo manual
    vector<Point> approx;
    approxPolyDP(conts[0], approx, 1.0, true);

    Moments m = moments(approx);
    Point2f centro(m.m10/m.m00, m.m01/m.m00);

    // PASO 1 y 3: Re-muestreo y Señal Compleja 2D
    int N = 64;
    vector<complex<float>> z;
    for(int n = 0; n < N; n++) {
        int idx = n * approx.size() / N;
        z.push_back(complex<float>((float)approx[idx].x - centro.x, (float)approx[idx].y - centro.y));
    }

    // PASO 4: FFT e Invarianza
    Mat complexMat(1, N, CV_32FC2, z.data());
    Mat fRes;
    dft(complexMat, fRes, DFT_COMPLEX_OUTPUT);

    vector<float> desc;
    Vec2f f0 = fRes.at<Vec2f>(0, 0);
    float mag_f0 = sqrt(f0[0]*f0[0] + f0[1]*f0[1]) + 1e-6f;

    for(int k = 1; k < 4; k++) {
        Vec2f fk = fRes.at<Vec2f>(0, k);
        desc.push_back(sqrt(fk[0]*fk[0] + fk[1]*fk[1]) / mag_f0);
    }

    // Clasificación por Distancia Euclidiana
    float dC = calcularDistancia(desc, patronCirculo);
    float dT = calcularDistancia(desc, patronTriangulo);
    float dQ = calcularDistancia(desc, patronCuadrado);

    string nombre;
    float minDist;
    if (dC < dT && dC < dQ) { nombre = "Circulo"; minDist = dC; }
    else if (dQ < dC && dQ < dT) { nombre = "Cuadrado"; minDist = dQ; }
    else { nombre = "Triangulo"; minDist = dT; }

    // Mejora de precisión: Inversa de la distancia normalizada
    float confianza = (1.0f / (1.0f + minDist)) * 100.0f;
    if (confianza > 99.9) confianza = 99.9;

    stringstream ss;
    ss << nombre << " (" << fixed << setprecision(1) << confianza << "%)\n";
    ss << "Valores: " << desc[0] << ", " << desc[1] << ", " << desc[2];

    return env->NewStringUTF(ss.str().c_str());
}