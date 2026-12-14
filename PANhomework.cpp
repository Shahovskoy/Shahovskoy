#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>
using std::string;
using std::vector;
// Базовые константы и параметры самолёта Ту-134 для варианта 12.
const double INF = std::numeric_limits<double>::infinity();
const double PI = 3.14159265358979323846;
// Исходные данные варианта 12.
const double Vn_kmh = 330.0, Vk_kmh = 840.0;
double Hn = 500.0, Hk = 7000.0;
double PMAX = 1.10;
const double MASS0 = 47000.0;
const double S = 127.0;
const double G = 9.81;
const double PHI_P = 1.0;
const double CY_MAX_ALLOWED = 1.30;
const vector<double> tabH = { 0, 500, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 11000 };
const vector<double> tabT = { 288.150, 284.900, 281.651, 275.154, 268.659, 262.166, 255.676,
                               249.187, 242.700, 236.215, 229.733, 223.252, 216.774 };
const vector<double> tabRho = { 1.22500, 1.16727, 1.11166, 1.00655, 0.909254, 0.819347, 0.736429,
                               0.660111, 0.590018, 0.526783, 0.467063, 0.413510, 0.364801 };
const vector<double> tabA = { 340.294, 338.370, 336.435, 332.532, 328.584, 324.589, 320.545,
                               316.452, 312.306, 308.105, 303.848, 299.532, 295.154 };
const vector<double> thH = { 0, 2, 4, 6, 8, 10, 11 };
const vector<double> thM = { 0.3, 0.4, 0.5, 0.6, 0.7, 0.8 };
const vector<vector<double>> thP = {
    {7750, 7250, 6740, 6510, 6570, 6620},
    {6905, 6675, 6445, 6215, 5985, 5755},
    {6335, 6105, 5875, 5645, 5415, 5185},
    {5212, 5095, 4978, 4862, 4745, 4628},
    {4330, 4290, 4250, 4220, 4190, 4165},
    {3600, 3560, 3520, 3490, 3490, 3550},
    {3150, 3150, 3170, 3200, 3230, 3270} };
const vector<double> cpH = { 2, 4, 8, 10, 11 };
const vector<double> cpC0 = { 0.8282, 0.8096, 0.7780, 0.7791, 0.7772 };
const vector<double> cpSl = { 0.476, 0.379, 0.309, 0.255, 0.244 };
const vector<double> cyA = { 4, 5, 6, 7, 8 };
const vector<double> cyV = { 0.23, 0.33, 0.41, 0.50, 0.57 };
const vector<double> plCy = { 0.25, 0.36, 0.444, 0.50, 0.647, 1.0 };
const vector<double> plCx = { 0.0186, 0.0226, 0.0266, 0.0303, 0.0408, 0.088 };
const vector<double> kmM = { 0.5, 0.6, 0.7, 0.75, 0.8, 0.82 };
const vector<double> kmK = { 16.6, 16.0, 15.5, 15.0, 13.5, 12.4 };
const vector<double> envH = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
const vector<double> envVmin = { 235, 242, 250, 262, 280, 298, 320, 352, 388, 435, 540 };
const vector<double> envVmax = { 614, 622, 648, 708, 762, 805, 847, 870, 878, 880, 877 };
// Решение системы нормальных уравнений для аппроксимации методом наименьших квадратов.
vector<double> gauss(vector<vector<double>> A, vector<double> b) {
    int n = (int)b.size();
    for (int k = 0; k < n; ++k) {
        int p = k;
        for (int i = k + 1; i < n; ++i)
            if (std::fabs(A[i][k]) > std::fabs(A[p][k])) p = i;
        std::swap(A[k], A[p]);
        std::swap(b[k], b[p]);
        for (int i = k + 1; i < n; ++i) {
            double f = A[i][k] / A[k][k];
            for (int j = k; j < n; ++j) A[i][j] -= f * A[k][j];
            b[i] -= f * b[k];
        }
    }
    vector<double> x(n);
    for (int i = n - 1; i >= 0; --i) {
        double s = b[i];
        for (int j = i + 1; j < n; ++j) s -= A[i][j] * x[j];
        x[i] = s / A[i][i];
    }
    return x;
}
vector<double> lsq(const vector<vector<double>>& B, const vector<double>& y) {
    size_t m = B[0].size(), N = B.size();
    vector<vector<double>> A(m, vector<double>(m, 0.0));
    vector<double> r(m, 0.0);
    for (size_t k = 0; k < m; ++k) {
        for (size_t j = 0; j < m; ++j)
            for (size_t i = 0; i < N; ++i) A[k][j] += B[i][k] * B[i][j];
        for (size_t i = 0; i < N; ++i) r[k] += B[i][k] * y[i];
    }
    return gauss(A, r);
}
double maxErr(const vector<vector<double>>& B, const vector<double>& c, const vector<double>& y) {
    double e = 0;
    for (size_t i = 0; i < B.size(); ++i) {
        double v = 0;
        for (size_t k = 0; k < c.size(); ++k) v += c[k] * B[i][k];
        e = std::max(e, std::fabs(v - y[i]) / std::fabs(y[i]));
    }
    return e * 100.0;
}
vector<vector<double>> polyBasis(const vector<double>& x, int deg, double scale) {
    vector<vector<double>> B;
    for (double xi : x) {
        vector<double> row;
        for (int k = 0; k <= deg; ++k) row.push_back(std::pow(xi / scale, k));
        B.push_back(row);
    }
    return B;
}
vector<double> cT, cRho, cA, cVmin, cVmax, cK, cP, cCp, cPolar, cCy;
vector<std::pair<string, double>> errors;
double polyval(const vector<double>& c, double x, double scale) {
    double t = x / scale, r = 0.0;
    for (int k = (int)c.size() - 1; k >= 0; --k) r = r * t + c[k];
    return r;
}
// Аппроксимирующие функции для параметров атмосферы и аэродинамики.
double rho(double H) { return polyval(cRho, H, 1000.0); }
double aSound(double H) { return polyval(cA, H, 1000.0); }
double Vmin(double H) { return polyval(cVmin, std::min(std::max(H, 0.0), 10000.0), 1000.0) / 3.6; }
double Vmax(double H) { return polyval(cVmax, std::min(std::max(H, 0.0), 10000.0), 1000.0) / 3.6; }
double Kmax(double M) { return polyval(cK, M, 1.0); }
// Номинальная тяга двух двигателей по высоте и числу Маха.
double PnomRaw(double H, double M) {
    double h = std::min(std::max(H, 0.0), 11000.0) / 1000.0;
    return cP[0] + cP[1] * h + cP[2] * h * h + cP[3] * h * h * h + M * (cP[4] + cP[5] * h + cP[6] * h * h);
}
// Линейная экстраполяция тяги при M < 0.3.
double Pnom(double H, double M) {
    if (M < 0.3) {
        const double p03 = PnomRaw(H, 0.3);
        const double p04 = PnomRaw(H, 0.4);
        return p03 + (M - 0.3) * (p04 - p03) / 0.1;
    }
    return PnomRaw(H, M);
}
// Удельный расход топлива как функция высоты и числа Маха.
double CpRaw(double h, double M) {
    return cCp[0] + cCp[1] * h + cCp[2] * h * h + M * (cCp[3] + cCp[4] * h);
}
// Линейная экстраполяция Cp ниже 2 км.
double Cp(double H, double M) {
    double h = std::min(H, 11000.0) / 1000.0;
    if (h < 2.0) {
        const double cp2 = CpRaw(2.0, M);
        const double cp4 = CpRaw(4.0, M);
        return cp2 + (h - 2.0) * (cp4 - cp2) / 2.0;
    }
    return CpRaw(h, M);
}
double Cy(double alpha_deg) { return cCy[0] + cCy[1] * alpha_deg; }
double Cx(double cy, double M) {
    double base = cPolar[0] + cPolar[1] * cy * cy;
    double Mm = std::min(M, 0.82);
    double f = (Mm > 0.5) ? Kmax(0.5) / Kmax(Mm) : 1.0;
    return base * std::max(f, 1.0);
}
void initApprox() {
    auto add = [&](const char* name, double e) { errors.push_back(std::make_pair(string(name), e)); };
    { auto B = polyBasis(tabH, 2, 1000.0);  cT = lsq(B, tabT);   add("T", maxErr(B, cT, tabT)); }
    { auto B = polyBasis(tabH, 3, 1000.0);  cRho = lsq(B, tabRho); add("rho", maxErr(B, cRho, tabRho)); }
    { auto B = polyBasis(tabH, 2, 1000.0);  cA = lsq(B, tabA);   add("a", maxErr(B, cA, tabA)); }
    { auto B = polyBasis(envH, 4, 1.0);     cVmin = lsq(B, envVmin); add("Vmin", maxErr(B, cVmin, envVmin)); }
    { auto B = polyBasis(envH, 4, 1.0);     cVmax = lsq(B, envVmax); add("Vmax", maxErr(B, cVmax, envVmax)); }
    { auto B = polyBasis(kmM, 3, 1.0);      cK = lsq(B, kmK);      add("Kmax", maxErr(B, cK, kmK)); }
    { auto B = polyBasis(cyA, 1, 1.0);      cCy = lsq(B, cyV);     add("Cy", maxErr(B, cCy, cyV)); }
    {
        vector<vector<double>> B;
        for (double c : plCy) B.push_back({ 1.0, c * c });
        cPolar = lsq(B, plCx);
        add("polar", maxErr(B, cPolar, plCx));
    }
    {
        vector<vector<double>> B; vector<double> y;
        for (size_t i = 0; i < thH.size(); ++i)
            for (size_t j = 0; j < thM.size(); ++j) {
                double h = thH[i], m = thM[j];
                B.push_back({ 1, h, h * h, h * h * h, m, m * h, m * h * h });
                y.push_back(thP[i][j]);
            }
        cP = lsq(B, y);
        add("P", maxErr(B, cP, y));
    }
    {
        vector<vector<double>> B; vector<double> y;
        for (size_t i = 0; i < cpH.size(); ++i)
            for (double m : {0.4, 0.5, 0.6, 0.7, 0.8}) {
                double h = cpH[i];
                B.push_back({ 1, h, h * h, m, m * h });
                y.push_back(cpC0[i] + cpSl[i] * (m - 0.5));
            }
        cCp = lsq(B, y);
        add("Cp", maxErr(B, cCp, y));
    }
}
struct Reg {
    double M, q, P_kgf, P_N, alpha, Cyv, X, Pcos, Cpv;
    bool ok;
};
// Расчёт параметров установившегося режима: подъёмная сила, сопротивление и тяга.
Reg regime(double H, double V, double m) {
    Reg r;
    r.M = V / aSound(H);
    r.q = rho(H) * V * V / 2.0;
    r.P_kgf = Pnom(H, r.M) * PMAX;
    r.P_N = r.P_kgf * G;
    double num = m * G - r.P_N * PHI_P / 57.3 - cCy[0] * r.q * S;
    double den = r.P_N / 57.3 + cCy[1] * r.q * S;
    r.alpha = num / den;
    r.Cyv = Cy(r.alpha);
    r.X = Cx(r.Cyv, r.M) * r.q * S;
    r.Pcos = r.P_N * std::cos((r.alpha + PHI_P) * PI / 180.0);
    r.Cpv = Cp(H, r.M);
    r.ok = (r.Cyv > 0.0) && (r.Cyv <= CY_MAX_ALLOWED);
    return r;
}
struct Seg {
    double t = INF, fuel = INF, L = INF;
    double alpha = 0, theta = 0;
};
// Перевод параметров участка в затраты времени, топлива и пройденное расстояние.
Seg finish(const Reg& r, double t, double theta_rad, double Vmean) {
    Seg s;
    if (!r.ok || !(t > 0.0) || !std::isfinite(t)) return s;
    s.t = t;
    s.fuel = r.P_kgf * r.Cpv * t / 3600.0;
    s.L = Vmean * std::cos(theta_rad) * t;
    s.alpha = r.alpha;
    s.theta = theta_rad * 180.0 / PI;
    return s;
}
// Участок разгона при постоянной высоте.
Seg Razgon(double H, double V1, double V2, double m) {
    double V = 0.5 * (V1 + V2);
    Reg r = regime(H, V, m);
    double net = r.Pcos - r.X;
    if (net <= 0.0) return Seg();
    return finish(r, m * (V2 - V1) / net, 0.0, V);
}
// Участок набора высоты при постоянной скорости.
Seg Podyom(double H1, double H2, double V, double m) {
    Reg r = regime(0.5 * (H1 + H2), V, m);
    double th = (r.Pcos - r.X) / (m * G);
    if (th <= 0.0) return Seg();
    return finish(r, (H2 - H1) / (V * std::sin(th)), th, V);
}
// Совмещённый участок разгона и набора высоты.
Seg RazgPod(double H1, double H2, double V1, double V2, double m) {
    double V = 0.5 * (V1 + V2), k = (V2 - V1) / (H2 - H1);
    Reg r = regime(0.5 * (H1 + H2), V, m);
    double th = (r.Pcos - r.X) / (m * (k * V + G));
    if (th <= 0.0 || k <= 0.0) return Seg();
    return finish(r, std::log(V2 / V1) / (k * th), th, V);
}
struct Grid {
    int n = 0;
    vector<double> Vs, Hs;
    vector<vector<Seg>> Sr, Sp, Spr;
    vector<vector<bool>> ok;
};
bool inEnvelope(double H, double V, bool useEnv) {
    return !useEnv || (V >= Vmin(H) - 1e-9 && V <= Vmax(H) + 1e-9);
}
// Матрицы ДП рассчитываются при постоянной начальной массе.
// Построение сетки и расчёт характеристик трёх типов переходов между узлами.
Grid buildGrid(int n, bool useEnv, double m) {
    Grid g; g.n = n;
    double Vn = Vn_kmh / 3.6, Vk = Vk_kmh / 3.6, dV = (Vk - Vn) / n, dH = (Hk - Hn) / n;
    int M = n + 1;
    for (int i = 0; i < M; ++i) g.Vs.push_back(Vn + i * dV);
    for (int j = 0; j < M; ++j) g.Hs.push_back(Hn + j * dH);
    g.ok.assign(M, vector<bool>(M));
    for (int j = 0; j < M; ++j)
        for (int i = 0; i < M; ++i) g.ok[j][i] = inEnvelope(g.Hs[j], g.Vs[i], useEnv);
    g.Sr.assign(M, vector<Seg>(n)); g.Sp.assign(n, vector<Seg>(M)); g.Spr.assign(n, vector<Seg>(n));
    for (int j = 0; j < M; ++j)
        for (int i = 0; i < n; ++i)
            if (g.ok[j][i] && g.ok[j][i + 1]) g.Sr[j][i] = Razgon(g.Hs[j], g.Vs[i], g.Vs[i + 1], m);
    for (int j = 0; j < n; ++j)
        for (int i = 0; i < M; ++i)
            if (g.ok[j][i] && g.ok[j + 1][i]) g.Sp[j][i] = Podyom(g.Hs[j], g.Hs[j + 1], g.Vs[i], m);
    for (int j = 0; j < n; ++j)
        for (int i = 0; i < n; ++i)
            if (g.ok[j][i] && g.ok[j + 1][i + 1]) g.Spr[j][i] = RazgPod(g.Hs[j], g.Hs[j + 1], g.Vs[i], g.Vs[i + 1], m);
    return g;
}
struct Step { int i, j; char kind; };
struct Sol {
    vector<vector<double>> C;
    vector<vector<char>> dir;
    vector<Step> path;
    double cost = INF;
};
double edgeCost(const Seg& s, int crit) { return crit == 0 ? s.t : s.fuel; }
// Динамическое программирование: поиск пути с минимумом времени (crit=0) или топлива (crit=1).
Sol solveDP(const Grid& g, int crit) {
    int n = g.n, M = n + 1;
    Sol sol;
    sol.C.assign(M, vector<double>(M, INF));
    sol.dir.assign(M, vector<char>(M, '-'));
    sol.C[n][n] = 0.0;
    for (int j = n; j >= 0; --j)
        for (int i = n; i >= 0; --i) {
            if (i == n && j == n) continue;
            if (!g.ok[j][i]) continue;
            double best = INF; char d = '-';
            if (i < n) { double c = edgeCost(g.Sr[j][i], crit) + sol.C[j][i + 1]; if (c < best) { best = c; d = 'R'; } }
            if (j < n) { double c = edgeCost(g.Sp[j][i], crit) + sol.C[j + 1][i]; if (c < best) { best = c; d = 'P'; } }
            if (i < n && j < n) { double c = edgeCost(g.Spr[j][i], crit) + sol.C[j + 1][i + 1]; if (c < best) { best = c; d = 'D'; } }
            sol.C[j][i] = best; sol.dir[j][i] = d;
        }
    sol.cost = sol.C[0][0];
    if (std::isfinite(sol.cost)) {
        int i = 0, j = 0;
        while (!(i == n && j == n)) {
            char d = sol.dir[j][i];
            sol.path.push_back({ i, j, d });
            if (d == 'R') ++i; else if (d == 'P') ++j; else { ++i; ++j; }
        }
    }
    return sol;
}
struct Pt { double L, H, V, alpha, theta, fuel, t, m, M; };
struct EdgeRes { char kind; double V1, V2, H1, H2, dt, dfuel, dL, alpha, theta; };
struct Traj {
    vector<Pt> pts; vector<EdgeRes> edges;
    double t = 0, fuel = 0, L = 0, m = MASS0;
    bool ok = true;
};
// Уточнение траектории с учётом выгорания топлива.
Traj refine(const Grid& g, const Sol& sol, int sub) {
    Traj tr;
    double m = MASS0, t = 0, L = 0, fuel = 0;
    tr.pts.push_back({ 0, g.Hs[0], g.Vs[0], 0, 0, 0, 0, m, g.Vs[0] / aSound(g.Hs[0]) });
    for (const Step& st : sol.path) {
        double V1 = g.Vs[st.i], H1 = g.Hs[st.j];
        double V2 = (st.kind == 'P') ? V1 : g.Vs[st.i + 1];
        double H2 = (st.kind == 'R') ? H1 : g.Hs[st.j + 1];
        EdgeRes e{ st.kind, V1, V2, H1, H2, 0, 0, 0, 0, 0 };
        for (int s = 0; s < sub; ++s) {
            double fa = (double)s / sub, fb = (double)(s + 1) / sub;
            double Va = V1 + (V2 - V1) * fa, Vb = V1 + (V2 - V1) * fb;
            double Ha = H1 + (H2 - H1) * fa, Hb = H1 + (H2 - H1) * fb;
            Seg sg = (st.kind == 'R') ? Razgon(H1, Va, Vb, m)
                : (st.kind == 'P') ? Podyom(Ha, Hb, V1, m)
                : RazgPod(Ha, Hb, Va, Vb, m);
            if (!std::isfinite(sg.t)) { tr.ok = false; return tr; }
            t += sg.t; L += sg.L; fuel += sg.fuel; m -= sg.fuel;
            e.dt += sg.t; e.dfuel += sg.fuel; e.dL += sg.L;
            e.alpha += sg.alpha * sg.t; e.theta += sg.theta * sg.t;
            tr.pts.push_back({ L, Hb, Vb, sg.alpha, sg.theta, fuel, t, m, Vb / aSound(Hb) });
        }
        e.alpha /= e.dt; e.theta /= e.dt;
        tr.edges.push_back(e);
    }
    tr.t = t; tr.fuel = fuel; tr.L = L; tr.m = m;
    return tr;
}
string cell(double v, int p = 2) {
    std::ostringstream o;
    if (std::isfinite(v)) o << std::fixed << std::setprecision(p) << v; else o << "inf";
    return o.str();
}
template <class F>
void printMatrix(const string& title, int rows, int cols, const vector<string>& rl, const vector<string>& cl, F get, int p = 2) {
    std::cout << "\n" << title << "\n" << std::setw(16) << "H \\ V";
    for (auto& c : cl) std::cout << std::setw(15) << c;
    std::cout << "\n";
    for (int r = rows - 1; r >= 0; --r) {
        std::cout << std::setw(16) << rl[r];
        for (int c = 0; c < cols; ++c) std::cout << std::setw(15) << cell(get(r, c), p);
        std::cout << "\n";
    }
}
template <class F>
void dumpCsv(const char* fn, int rows, int cols, F get) {
    std::ofstream f(fn);
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) { double v = get(r, c); f << (c ? "," : "") << (std::isfinite(v) ? v : -1); }
        f << "\n";
    }
}
const char* kindName(char k) { return k == 'R' ? "Acceleration" : k == 'P' ? "Climb" : "Accel-climb"; }
void report(const Grid& g, const Sol& sol, const Traj& tr, int crit, const char* tag) {
    std::cout << "\n--- Optimal path, criterion: " << (crit == 0 ? "minimum time" : "minimum fuel consumption") << " ---\n";
    std::cout << " N  segment         V1->V2, km/h        H1->H2, m     dt, s   dm, kg   dL, km  alpha  theta\n";
    int k = 1; double tc = 0, fc = 0, lc = 0;
    for (auto& e : tr.edges) {
        tc += e.dt; fc += e.dfuel; lc += e.dL;
        std::cout << std::setw(2) << k++ << "  " << std::left << std::setw(14) << kindName(e.kind) << std::right
            << std::setw(8) << cell(e.V1 * 3.6, 1) << "->" << std::setw(6) << cell(e.V2 * 3.6, 1)
            << std::setw(8) << cell(e.H1, 0) << "->" << std::setw(5) << cell(e.H2, 0)
            << std::setw(9) << cell(e.dt, 1) << std::setw(8) << cell(e.dfuel, 1) << std::setw(8) << cell(e.dL / 1000, 1)
            << std::setw(7) << cell(e.alpha, 2) << std::setw(7) << cell(e.theta, 2) << "\n";
    }
    std::cout << "TOTAL (with dm/dt): time " << cell(tr.t, 1) << " s (" << cell(tr.t / 60, 2) << " min), fuel "
        << cell(tr.fuel, 1) << " kg, range " << cell(tr.L / 1000, 1) << " km, final mass " << cell(tr.m, 0) << " kg\n";
    double td = 0, fd = 0, ld = 0;
    for (const Step& s : sol.path) {
        const Seg& sg = (s.kind == 'R') ? g.Sr[s.j][s.i] : (s.kind == 'P') ? g.Sp[s.j][s.i] : g.Spr[s.j][s.i];
        td += sg.t; fd += sg.fuel; ld += sg.L;
    }
    std::cout << "By DP matrices (m = const): time " << cell(td, 1) << " s, fuel " << cell(fd, 1) << " kg, range " << cell(ld / 1000, 1) << " km\n";
    {
        std::ofstream f(string("tab_") + tag + ".csv");
        f << "n,kind,V1_kmh,V2_kmh,H1_m,H2_m,alpha_deg,theta_deg,dt_s,dfuel_kg,dL_km,t_s,fuel_kg,L_km\n";
        double a = 0, b = 0, c = 0; int q = 1;
        for (auto& e : tr.edges) {
            a += e.dt; b += e.dfuel; c += e.dL;
            f << q++ << "," << e.kind << "," << e.V1 * 3.6 << "," << e.V2 * 3.6 << "," << e.H1 << "," << e.H2 << ","
                << e.alpha << "," << e.theta << "," << e.dt << "," << e.dfuel << "," << e.dL / 1000 << "," << a << "," << b << "," << c / 1000 << "\n";
        }
    }
    {
        std::ofstream f(string("prof_") + tag + ".csv");
        f << "L_km,H_m,V_kmh,alpha_deg,theta_deg,fuel_kg,t_s,mass_kg,M\n";
        for (auto& p : tr.pts) f << p.L / 1000 << "," << p.H << "," << p.V * 3.6 << "," << p.alpha << "," << p.theta << ","
            << p.fuel << "," << p.t << "," << p.m << "," << p.M << "\n";
    }
}
// Подготовка аппроксимаций, расчёт матриц ДП и уточнение оптимальных траекторий.
int main(int argc, char** argv) {
    int n = 40;
    if (argc > 1) n = std::atoi(argv[1]);
    if (argc > 2) PMAX = std::atof(argv[2]);

    std::cout << "Raschet optimalnogo poleta samoleta Tu-134 (variant 12)\n";
    std::cout << "Vvedite nachalnuyu vysotu, m (0-10000): ";
    if (!(std::cin >> Hn)) {
        std::cerr << "Oshibka: nekorrektno zadana nachalnaya vysota.\n";
        return 1;
    }
    std::cout << "Vvedite konechnuyu vysotu, m (0-10000): ";
    if (!(std::cin >> Hk)) {
        std::cerr << "Oshibka: nekorrektno zadana konechnaya vysota.\n";
        return 1;
    }
    if (Hn < 0.0 || Hn > 10000.0 || Hk < 0.0 || Hk > 10000.0 || Hk <= Hn) {
        std::cerr << "Oshibka: vysoty dolzhny byt v diapazone 0-10000 m, "
            "a konechnaya vysota dolzhna byt bolshe nachalnoy.\n";
        return 1;
    }
    if (n < 2 || n > 500) {
        std::cerr << "Oshibka: chislo intervalov n dolzhno byt ot 2 do 500.\n";
        return 1;
    }
    initApprox();
    {
        std::ofstream f("coeffs.csv");
        auto put = [&](const char* name, const vector<double>& c) {
            for (size_t k = 0; k < c.size(); ++k) f << name << k << "," << std::setprecision(12) << c[k] << "\n";
            };
        put("T", cT); put("rho", cRho); put("a", cA); put("vmin", cVmin); put("vmax", cVmax); put("K", cK);
        put("P", cP); put("Cp", cCp); put("cx", cPolar); put("cy", cCy);
        for (auto& e : errors) f << "err_" << e.first << "," << e.second << "\n";
        std::cout << "=== Least squares results (max relative error, %) ===\n";
        for (auto& e : errors) std::cout << "  " << std::setw(6) << e.first << ": " << cell(e.second, 2) << "\n";
        std::cout << "  Cy = " << cCy[0] << " + " << cCy[1] << "*alpha;  Cx = " << cPolar[0] << " + " << cPolar[1] << "*Cy^2;  Kmax = "
            << 1.0 / (2 * std::sqrt(cPolar[0] * cPolar[1])) << "\n";
        std::ofstream c("curves.csv");
        c << "H,T,rho,a,vmin,vmax\n";
        for (double H = 0; H <= 11000; H += 100)
            c << H << "," << polyval(cT, H, 1000) << "," << rho(H) << "," << aSound(H) << "," << Vmin(H) * 3.6 << "," << Vmax(H) * 3.6 << "\n";
        std::ofstream t("thrust_cp.csv");
        t << "H,M,P_kgf_nom,Cp\n";
        for (double H = 0; H <= 10000; H += 500)
            for (double M = 0.3; M <= 0.8001; M += 0.1) t << H << "," << M << "," << Pnom(H, M) << "," << Cp(H, M) << "\n";
    }
    Grid g = buildGrid(n, true, MASS0);
    if (!g.ok.front().front() || !g.ok.back().back()) {
        std::cerr << "Oshibka: nachalnaya ili konechnaya tochka nahoditsya vne dopustimoy "
            "oblasti skorostey dlya vybrannoy vysoty.\n";
        return 1;
    }
    int M = n + 1;
    vector<string> vNodes, vInt, hNodes, hInt;
    for (int i = 0; i <= n; ++i) vNodes.push_back(cell(g.Vs[i] * 3.6, 1));
    for (int i = 0; i < n; ++i) vInt.push_back(cell(g.Vs[i] * 3.6, 0) + "-" + cell(g.Vs[i + 1] * 3.6, 0));
    for (int j = 0; j <= n; ++j) hNodes.push_back(cell(g.Hs[j], 0));
    for (int j = 0; j < n; ++j) hInt.push_back(cell(g.Hs[j], 0) + "-" + cell(g.Hs[j + 1], 0));
    printMatrix("Acceleration matrix, time, s:", M, n, hNodes, vInt, [&](int r, int c) { return g.Sr[r][c].t; });
    printMatrix("Climb matrix, time, s:", n, M, hInt, vNodes, [&](int r, int c) { return g.Sp[r][c].t; });
    printMatrix("Accel-climb matrix, time, s:", n, n, hInt, vInt, [&](int r, int c) { return g.Spr[r][c].t; });
    printMatrix("Acceleration matrix, fuel, kg:", M, n, hNodes, vInt, [&](int r, int c) { return g.Sr[r][c].fuel; }, 1);
    printMatrix("Climb matrix, fuel, kg:", n, M, hInt, vNodes, [&](int r, int c) { return g.Sp[r][c].fuel; }, 1);
    printMatrix("Accel-climb matrix, fuel, kg:", n, n, hInt, vInt, [&](int r, int c) { return g.Spr[r][c].fuel; }, 1);
    dumpCsv("mat_time_razgon.csv", M, n, [&](int r, int c) { return g.Sr[r][c].t; });
    dumpCsv("mat_time_podyom.csv", n, M, [&](int r, int c) { return g.Sp[r][c].t; });
    dumpCsv("mat_time_razgpod.csv", n, n, [&](int r, int c) { return g.Spr[r][c].t; });
    dumpCsv("mat_fuel_razgon.csv", M, n, [&](int r, int c) { return g.Sr[r][c].fuel; });
    dumpCsv("mat_fuel_podyom.csv", n, M, [&](int r, int c) { return g.Sp[r][c].fuel; });
    dumpCsv("mat_fuel_razgpod.csv", n, n, [&](int r, int c) { return g.Spr[r][c].fuel; });
    for (int crit = 0; crit < 2; ++crit) {
        Sol sol = solveDP(g, crit);
        if (!std::isfinite(sol.cost)) {
            std::cerr << "\nOshibka: dlya zadannyh vysot ne naydena dopustimaya traektoriya.\n";
            continue;
        }
        std::cout << "\nDinamicheskoe programmirovanie, kriteriy: " << (crit == 0 ? "minimum time" : "minimum fuel consumption") << " ====";
        printMatrix(crit == 0 ? "Final matrix, time to the end point, s:" : "Final matrix, fuel to the end point, kg:",
            M, M, hNodes, vNodes, [&](int r, int c) { return sol.C[r][c]; }, crit == 0 ? 2 : 1);
        dumpCsv(crit == 0 ? "mat_time_total.csv" : "mat_fuel_total.csv", M, M, [&](int r, int c) { return sol.C[r][c]; });
        Traj tr = refine(g, sol, 50);
        if (!tr.ok) {
            std::cerr << "Oshibka pri utochnenii traektorii s uchetom rashoda topliva.\n";
            continue;
        }
        report(g, sol, tr, crit, crit == 0 ? "time" : "fuel");
    }
    {
        Grid g0 = buildGrid(n, false, MASS0);
        Sol s0 = solveDP(g0, 0); Traj t0 = refine(g0, s0, 50);
        Sol s1 = solveDP(g0, 1); Traj t1 = refine(g0, s1, 50);
        std::cout << "\nWithout flight envelope: min time -> " << cell(t0.t, 1) << " s / " << cell(t0.fuel, 1)
            << " kg;  min fuel -> " << cell(t1.t, 1) << " s / " << cell(t1.fuel, 1) << " kg\n";
    }
    std::cout << "\n=== Convergence with the number of intervals n ===\n";
    std::ofstream cv("convergence.csv");
    cv << "n,crit,t_s,fuel_kg,L_km\n";
    for (int nn : {5, 10, 20, 40, 80}) {
        Grid gg = buildGrid(nn, true, MASS0);
        for (int crit = 0; crit < 2; ++crit) {
            Sol s = solveDP(gg, crit); Traj t = refine(gg, s, 50);
            std::cout << "  n = " << std::setw(2) << nn << (crit == 0 ? "  min time: " : "  min fuel: ")
                << cell(t.t, 1) << " s, " << cell(t.fuel, 1) << " kg, " << cell(t.L / 1000, 1) << " km\n";
            cv << nn << "," << crit << "," << t.t << "," << t.fuel << "," << t.L / 1000 << "\n";
        }
        if (nn == 40) {
            for (int crit = 0; crit < 2; ++crit) {
                Sol s = solveDP(gg, crit); Traj t = refine(gg, s, 10);
                std::ofstream f(crit == 0 ? "prof_time_n40.csv" : "prof_fuel_n40.csv");
                f << "L_km,H_m,V_kmh,alpha_deg,fuel_kg,t_s\n";
                for (auto& p : t.pts) f << p.L / 1000 << "," << p.H << "," << p.V * 3.6 << "," << p.alpha << "," << p.fuel << "," << p.t << "\n";
            }
        }
    }
    return 0;
}