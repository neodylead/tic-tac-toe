#ifndef LINE_IN_TEXT_HPP_INCLUDED
#define LINE_IN_TEXT_HPP_INCLUDED

class LineInText : public Widget {
protected:
    std::string _s;
public:
    LineInText(int x, int y, int sx, int sy);
    virtual void draw() ;
    virtual bool handle(genv::event ev);
    virtual bool is_checked() ;

};


#endif // LINE_IN_TEXT_HPP_INCLUDED
