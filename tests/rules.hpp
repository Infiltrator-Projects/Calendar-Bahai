// SPDX-License-Identifier: GPL-3.0-or-later
// Independent forward enumeration. See docs/GUIDE.pdf for epochs and sources.

template<class Append> void construct(Append add) {
    constexpr int march[]={21,20,20,21,21,20,20,21,21,20,20,21,21,20,20,20,21,20,20,20,21,20,20,20,21,20,20,20,21,20,20,20,21,20,20,20,21,20,20,20,21,20,20,20,20,20,20,20,20,20};
    auto start=[&](int g){return civil(g,3,g<2015?21:march[g-2015]);};
    for(int g=1844;g<=2063;++g) {
        I j=start(g);
        for(int m=1;m<=18;++m){add(j,g-1843,m,19); j+=19;}
        auto last=start(g+1)-19;
        add(j,g-1843,0,int(last-j),0,true);
        add(last,g-1843,19,19);
    }
}
F fields(Period a,int d) {
    F f{a.year,a.month,d+base,a.aux,a.special};

    return f;
}
I year_target([[maybe_unused]] const std::vector<Period>& v,I i,int delta) {
    return i+delta*20;
}
