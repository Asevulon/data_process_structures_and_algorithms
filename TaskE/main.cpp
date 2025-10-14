#include <iostream>
#include <vector>
#include <algorithm>
#include <random>

using namespace std;

struct Point3D
{
    int x, y, z;
};

using Projection = pair<int, int> (*)(const Point3D &);

Projection projOxy = [](const Point3D &p)
{ return make_pair(p.x, p.y); };
Projection projOyz = [](const Point3D &p)
{ return make_pair(p.y, p.z); };
Projection projOxz = [](const Point3D &p)
{ return make_pair(p.x, p.z); };

bool isTrivial(const vector<Point3D> &points, Projection proj)
{
    int n = points.size();
    vector<pair<int, int>> p2d(n);
    for (int i = 0; i < n; i++)
    {
        p2d[i] = proj(points[i]);
    }

    int sign = 0;
    for (int i = 0; i < n; i++)
    {
        int j = (i + 1) % n;
        int k = (i + 2) % n;
        auto a = p2d[i];
        auto b = p2d[j];
        auto c = p2d[k];
        long long cross = (b.first - a.first) * (c.second - b.second) - (b.second - a.second) * (c.first - b.first);
        if (cross == 0)
            return false;
        int s = (cross > 0) ? 1 : -1;
        if (sign == 0)
        {
            sign = s;
        }
        else if (sign != s)
        {
            return false;
        }
    }
    return true;
}

bool isGood(const vector<Point3D> &points, const vector<int> &perm)
{
    vector<Point3D> permutedPoints;
    for (int idx : perm)
    {
        permutedPoints.push_back(points[idx]);
    }

    if (isTrivial(permutedPoints, projOxy))
        return false;
    if (isTrivial(permutedPoints, projOyz))
        return false;
    if (isTrivial(permutedPoints, projOxz))
        return false;
    return true;
}

int main()
{
    int n;
    cin >> n;
    vector<Point3D> points(n);
    for (int i = 0; i < n; i++)
    {
        cin >> points[i].x >> points[i].y >> points[i].z;
    }

    vector<int> perm(n);
    for (int i = 0; i < n; i++)
    {
        perm[i] = i;
    }

    random_device rd;
    mt19937 g(rd());

    while (true)
    {
        shuffle(perm.begin(), perm.end(), g);

        int inversions = 0;
        for (int i = 0; i < n; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                if (perm[i] > perm[j])
                {
                    inversions++;
                }
            }
        }

        if (inversions % 2 == 0)
        {
            swap(perm[0], perm[1]);
        }

        if (isGood(points, perm))
        {
            for (int i = 0; i < n; i++)
            {
                cout << perm[i] + 1 << " ";
            }
            cout << endl;
            break;
        }
    }

    return 0;
}