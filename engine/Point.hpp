#ifndef POINT_
#define POINT_

template <typename T>
class Point {
    T x, y;
public:
    Point();
    Point(T, T);

    T get_x();
    T get_y();
    void set_x(T);
    void set_y(T);

    void inc_x(); 
    void dec_x();
    void inc_y();
    void dec_y();
};

template <typename T> 
Point<T>::Point() : Point<T>(0, 0) {}

template <typename T>
Point<T>::Point(T x, T y) : x(x), y(y) {}

template <typename T>
T Point<T>::get_x() 
{
    return x;
}

template <typename T>
T Point<T>::get_y()
{
    return y;
}

template <typename T>
void Point<T>::set_x(T _x)
{
    x = _x;
}

template <typename T>
void Point<T>::set_y(T _y)
{
    y = _y;
}

template <typename T>
void Point<T>::inc_x()
{
    x++;
}

template <typename T>
void Point<T>::dec_x()
{
    x--;
}

template <typename T>
void Point<T>::inc_y()
{
    y++;
}

template <typename T>
void Point<T>::dec_y()
{
    y--;
}

#endif
