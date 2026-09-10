import math, datetime as dt
from sgp4.api import Satrec, jday

# Observador: Instituto Tecnologico de Pabellon de Arteaga, Ags. (aprox.)
lat_deg, lon_deg, alt_m = 22.150, -102.267, 1900.0
UTC_OFFSET = -6  # Aguascalientes (sin horario de verano desde 2022)

lines = open("tle_57166.txt").read().splitlines()
l1 = [l for l in lines if l.startswith("1 ")][0]
l2 = [l for l in lines if l.startswith("2 ")][0]
sat = Satrec.twoline2rv(l1, l2)

def gmst(jd_ut1):
    T = (jd_ut1 - 2451545.0) / 36525.0
    g = 280.46061837 + 360.98564736629*(jd_ut1-2451545.0) + 0.000387933*T*T - T*T*T/38710000.0
    return math.radians(g % 360.0)

def observer_ecef():
    a = 6378.137; e2 = 6.69437999014e-3
    lat = math.radians(lat_deg); lon = math.radians(lon_deg)
    N = a/math.sqrt(1-e2*math.sin(lat)**2)
    x = (N+alt_m/1000)*math.cos(lat)*math.cos(lon)
    y = (N+alt_m/1000)*math.cos(lat)*math.sin(lon)
    z = (N*(1-e2)+alt_m/1000)*math.sin(lat)
    return x,y,z

ox,oy,oz = observer_ecef()
lat = math.radians(lat_deg); lon = math.radians(lon_deg)

def look(t):
    jd, fr = jday(t.year,t.month,t.day,t.hour,t.minute,t.second+t.microsecond/1e6)
    e, r, v = sat.sgp4(jd, fr)
    if e != 0: return None
    th = gmst(jd+fr)
    # TEME -> ECEF (rotacion simple por GMST)
    x = r[0]*math.cos(th)+r[1]*math.sin(th)
    y = -r[0]*math.sin(th)+r[1]*math.cos(th)
    z = r[2]
    vx = v[0]*math.cos(th)+v[1]*math.sin(th) + 7.2921159e-5*y
    vy = -v[0]*math.sin(th)+v[1]*math.cos(th) - 7.2921159e-5*x
    vz = v[2]
    dx,dy,dz = x-ox, y-oy, z-oz
    # ENU
    e_ = -math.sin(lon)*dx + math.cos(lon)*dy
    n_ = -math.sin(lat)*math.cos(lon)*dx - math.sin(lat)*math.sin(lon)*dy + math.cos(lat)*dz
    u_ =  math.cos(lat)*math.cos(lon)*dx + math.cos(lat)*math.sin(lon)*dy + math.sin(lat)*dz
    rng = math.sqrt(dx*dx+dy*dy+dz*dz)
    el = math.degrees(math.asin(u_/rng))
    az = math.degrees(math.atan2(e_, n_)) % 360
    vr = (dx*vx+dy*vy+dz*vz)/rng  # km/s (positivo = alejandose)
    return el, az, rng, vr

start = dt.datetime.now(dt.timezone.utc).replace(second=0, microsecond=0, tzinfo=None)
end = start + dt.timedelta(days=3)
step = dt.timedelta(seconds=10)
t = start
passes = []
cur = None
while t < end:
    L = look(t)
    if L:
        el, az, rng, vr = L
        if el > 0:
            if cur is None:
                cur = dict(aos=t, aos_az=az, max_el=el, max_t=t, max_az=az, min_rng=rng, dop=[])
            if el > cur["max_el"]:
                cur.update(max_el=el, max_t=t, max_az=az)
            cur["min_rng"] = min(cur["min_rng"], rng)
            cur["dop"].append(-137.9e6*vr/299792.458)
        else:
            if cur is not None:
                cur["los"] = t; cur["los_az"] = az
                passes.append(cur); cur = None
    t += step

print(f"TLE epoca: {l1[18:32]}  | Observador: {lat_deg}N {abs(lon_deg)}W {alt_m:.0f} m | hora local = UTC{UTC_OFFSET:+d}")
print("Pases de METEOR-M N2-3 (NORAD 57166) con elevacion > 0 en los proximos 3 dias:")
print("  AOS (local)         LOS (local)    dur(min)  maxEl  az AOS->max->LOS   dist min(km)  Doppler(kHz)  sentido   util>20deg")
for p in passes:
    dur = (p["los"]-p["aos"]).total_seconds()/60
    aos_l = p["aos"]+dt.timedelta(hours=UTC_OFFSET); los_l = p["los"]+dt.timedelta(hours=UTC_OFFSET)
    sentido = "ascendente (S->N)" if p["aos_az"] > 90 and p["aos_az"] < 270 else "descendente (N->S)"
    dia = "dia" if 7 <= aos_l.hour < 19 else "noche(IR)"
    print(f"  {aos_l:%Y-%m-%d %H:%M}   {los_l:%H:%M}     {dur:5.1f}    {p['max_el']:5.1f}  {p['aos_az']:3.0f}->{p['max_az']:3.0f}->{p['los_az']:3.0f}     {p['min_rng']:6.0f}     {max(p['dop'])/1e3:+.1f}/{min(p['dop'])/1e3:+.1f}   {sentido} {dia}  {'SI' if p['max_el']>=20 else 'no'}")
