#include "TimeTag_module.h"


// Maggiore o uguale
bool operator >= (const TimeTag &t1, const TimeTag &t2)
{
    // compare years
    if (t1.year > t2.year)
    {
	    return true ;
    }
    else if (t1.year <t1.year)
    {
	    return false ;
    }
    // if equal, compare days
    else
    {
	    if (t1.doy > t2.doy)
	    {
		    return true;
	    }
	    else if (t1.doy < t2.doy)
	    {
		    return false;
	    }
	    // if equal, compare seconds
	    else
	    {	
		    if (t1.sod > t2.sod)
		    {
			    return true;
		    }
		    else if (t1.sod < t2.sod)
		    {
			    return false;
		    }
		    // if qeual, compare pico
		    else
		    {
			    if (t1.pico > t2.pico)
			    {
				    return true;
			    }
			    else if (t1.pico < t2.pico)
			    {
				    return false;
			    }
			    else
			    {	    
				    // equal
				    return true;
			    }
		    }
	    }
    }
}


//Minore o uguale
bool operator <= (const TimeTag &t1, const TimeTag &t2)
{
    // compare years
    if (t1.year < t2.year)
    {
	    return true;
    }
    else if (t1.year > t1.year)
    {
	    return false;
    }
    // if equal, compare days
    else
    {
	    if (t1.doy < t2.doy)
	    {
		    return true;
	    }
	    else if (t1.doy > t2.doy)
	    {
		    return false;
	    }
	    // if equal, compare seconds
	    else
	    {	
		    if (t1.sod < t2.sod)
		    {
			    return true;
		    }
		    else if (t1.sod >  t2.sod)
		    {
			    return false;
		    }
		    // if qeual, compare pico
		    else
		    {
			    if (t1.pico < t2.pico)
			    {
				    return true;
			    }
			    else if (t1.pico > t2.pico)
			    {
				    return false;
			    }
			    else
			    {	    
				    // equal
				    return true;
			    }
		    }
	    }
    }
}
// Uguale
bool operator == (const TimeTag &t1, const TimeTag &t2)
{
	bool b;
	b = false;
	if (t1.year == t2.year && t1.doy == t2.doy && t1.sod == t2.sod && t1.pico == t2.pico)
	{
		b = true;
	}
	return b;
}	
		

//Minore
bool operator < (const TimeTag &t1, const TimeTag &t2)
{
    // compare years
    if (t1.year < t2.year)
    {
	    return true;
    }
    else if (t1.year > t1.year)
    {
	    return false;
    }
    // if equal, compare days
    else
    {
	    if (t1.doy < t2.doy)
	    {
		    return true;
	    }
	    else if (t1.doy > t2.doy)
	    {
		    return false;
	    }
	    // if equal, compare seconds
	    else
	    {	
		    if (t1.sod < t2.sod)
		    {
			    return true;
		    }
		    else if (t1.sod >  t2.sod)
		    {
			    return false;
		    }
		    // if qeual, compare pico
		    else
		    {
			    if (t1.pico < t2.pico)
			    {
				    return true;
			    }
			    else if (t1.pico > t2.pico)
			    {
				    return false;
			    }
			    else
			    {	    
				    return false;
			    }
		    }
	    }
    }
}



// Maggiore
bool operator > (const TimeTag &t1, const TimeTag &t2)
{
    // compare years
    if (t1.year > t2.year)
    {
	    return true ;
    }
    else if (t1.year <t1.year)
    {
	    return false ;
    }
    // if equal, compare days
    else
    {
	    if (t1.doy > t2.doy)
	    {
		    return true;
	    }
	    else if (t1.doy < t2.doy)
	    {
		    return false;
	    }
	    // if equal, compare seconds
	    else
	    {	
		    if (t1.sod > t2.sod)
		    {
			    return true;
		    }
		    else if (t1.sod < t2.sod)
		    {
			    return false;
		    }
		    // if qeual, compare pico
		    else
		    {
			    if (t1.pico > t2.pico)
			    {
				    return true;
			    }
			    else if (t1.pico < t2.pico)
			    {
				    return false;
			    }
			    else
			    {	    
				    return false;
			    }
		    }
	    }
    }
}
