#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

typedef pair<int, int> Point;	//Renamed pair as Point

// Cross product to check orientation
int cross(Point a, Point b, Point c) 
{
    return (b.first - a.first) * (c.second - a.second) -
           (b.second - a.second) * (c.first - a.first);
}

// Merge two convex hulls
vector<Point> mergeHulls(const vector<Point>& left, const vector<Point>& right) 
{
	//Putting all the points in the merged hull
    vector<Point> merged = left;
    for (auto p : right) merged.push_back(p);

    // Build convex hull using Graham scan
    sort(merged.begin(), merged.end());
    vector<Point> hull;

    // Lower hull
    for (auto p : merged) 
	{
        while (hull.size() >= 2 && cross(hull[hull.size()-2], hull.back(), p) <= 0)
            hull.pop_back();
        hull.push_back(p);
    }

    // Upper hull
    int lowerSize = hull.size();
    for (int i = merged.size() - 2; i >= 0; i--) 
	{
        while (hull.size() > lowerSize && cross(hull[hull.size()-2], hull.back(), merged[i]) <= 0)
            hull.pop_back();
        hull.push_back(merged[i]);
    }

    hull.pop_back(); // Remove duplicate point
    return hull;
}

// Recursive divide and conquer
vector<Point> convexHull(vector<Point>& points) 
{
    if (points.size() <= 5)		//Base case for Graham Scan
	{
        sort(points.begin(), points.end());
        vector<Point> hull;

        for (auto p : points) 
		{
            while (hull.size() >= 2 && cross(hull[hull.size()-2], hull.back(), p) <= 0)
                hull.pop_back();
            hull.push_back(p);
        }

        int lowerSize = hull.size();	//Right hull size.
        for (int i = points.size() - 2; i >= 0; i--) 
		{
            while (hull.size() > lowerSize && cross(hull[hull.size()-2], hull.back(), points[i]) <= 0)
                hull.pop_back();
            hull.push_back(points[i]);
        }

        hull.pop_back();	// Remove duplicate point	
        return hull;
    }
 
    int mid = points.size() / 2;
    //Splitting into 2 sub-parts
    vector<Point> left(points.begin(), points.begin() + mid);	
    vector<Point> right(points.begin() + mid, points.end());

    vector<Point> leftHull = convexHull(left);	//Left hull	
    vector<Point> rightHull = convexHull(right);	//Right hull
	//Combining both hull results
    return mergeHulls(leftHull, rightHull);
}

int main() 
{
    int n;
    cout << "Enter number of points: ";
    cin >> n;

    vector<Point> points(n);
    cout << "Enter the points (x y):\n";
    for (int i = 0; i < n; i++)
        cin >> points[i].first >> points[i].second;

    sort(points.begin(), points.end());
    vector<Point> hull = convexHull(points);	//Values of the convex hull polygon.

    cout << "Convex Hull:\n";
    for (auto p : hull)
        cout << "(" << p.first << ", " << p.second << ")\n";
    return 0;
}
