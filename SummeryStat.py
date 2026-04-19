import numpy as np

def genSummStats(inff, rc, ds):

    x = np.arange(0,len(inff))        

    inff_max = np.max(inff)
    inff_tmax = x[inff == inff_max][0]
    inff_tzero = 200 * (1 + inff[-1]) if sum(inff == 0) == 0 else x[inff == 0][0] 
    inff_tmidf = inff_tmax if inff_max < 0.5 else x[inff >= 0.5][0]
    inff_tmidl = inff_tmax if inff_max < 0.5 else x[inff >= 0.5][-1]
    critical_zone = inff_tmidl - inff_tmidf
    initial_growth = inff[1] / inff[0]
    rc_reaction = rc[1]
    rc_total = np.sum(rc)
    inf_gr = (inff_max - inff[0])/inff_tmax
    rc_growth = np.sum(rc[:inff_tmax])

    degrees = np.arange(0,31)
    avg_degree = np.sum(ds * degrees)/np.sum(ds)
    var_degree = np.sum(ds * (degrees - avg_degree)**2)/np.sum(ds)

    # print(inff_tmidf)
    # print(inff_tmidl)

    return {"inff_max" : inff_max, "inff_tmax" : inff_tmax, "inff_tzero" : inff_tzero,
            "critical_zone" : critical_zone, "initial_growth": initial_growth, "rc_total" : rc_total, "avg_degree" : avg_degree,
            "inf_gr" : inf_gr, "rc_growth" : rc_growth, "var_degree" : var_degree, "rc_reaction" : rc_reaction}