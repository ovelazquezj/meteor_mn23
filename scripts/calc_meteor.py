import math

c = 299_792_458.0
k_dBW = -228.6  # 10log10(k) dBW/Hz/K
Re = 6371.0
h = 820.0
f = 137.9e6
lam = c / f

print("=== 1. Dipolo a 137.9 MHz ===")
print(f"lambda = {lam:.4f} m")
print(f"lambda/2 (teorico, hilo infinitamente delgado) = {lam/2*100:.1f} cm")
for name, K in [("clasico 143/f (dipolo recto, varilla delgada, vf~0.95)", 143), ("9A4QV 147/f (V-dipolo 120 grados)", 147)]:
    L = K / 137.9
    print(f"{name}: L total = {L*100:.1f} cm ; cada brazo = {L/2*100:.1f} cm")
print(f"Un cuarto de onda (altura optima sobre plano) = {lam/4*100:.1f} cm ; 3/4 lambda = {3*lam/4*100:.1f} cm")

print("\n=== 2. Geometria de pases (h=820 km) ===")
T_orb = 2*math.pi*math.sqrt((Re+h)**3/398600.4418)  # s
print(f"Periodo orbital = {T_orb/60:.1f} min ; velocidad = {math.sqrt(398600.4418/(Re+h)):.3f} km/s")
omega = 360.0/(T_orb/60)  # deg/min
print(f"Velocidad angular vista desde el centro de la Tierra = {omega:.3f} deg/min")
def slant(el_deg):
    e = math.radians(el_deg)
    return -Re*math.sin(e) + math.sqrt((Re*math.sin(e))**2 + 2*Re*h + h*h)
def central_angle(el_deg):
    e = math.radians(el_deg)
    return math.degrees(math.acos(Re*math.cos(e)/(Re+h))) - el_deg
for el in [0, 5, 10, 15, 20, 30, 45, 60, 90]:
    g = central_angle(el)
    print(f"el={el:2d} deg: distancia={slant(el):7.1f} km, angulo central={g:5.2f} deg, radio cobertura={g*111.2:6.0f} km, duracion max por encima={2*g/omega:5.1f} min")
v = math.sqrt(398600.4418/(Re+h))
vr_max = v*Re/(Re+h)  # radial vel at horizon approx
print(f"Doppler max (horizonte) = +/-{f*vr_max*1000/c/1e3:.2f} kHz ; error 1 ppm del TCXO = {f*1e-6:.0f} Hz")

print("\n=== 3. Balance de enlace LRPT 137.9 MHz ===")
def fspl(d_km):
    return 20*math.log10(d_km*1000) + 20*math.log10(f) - 147.55
EIRP_nom = 10*math.log10(5.0)   # 5 W -> 7 dBW (spec 3.2..8 dBW)
print(f"EIRP nominal = {EIRP_nom:.1f} dBW (5 W); caso N2-3 antena mal desplegada: {EIRP_nom-6:.1f} dBW (-6 dB)")
Rs = 72e3
Rb_info = 72e3  # bits/s tras codigo conv 1/2
# Noise
def T_ext(Fa_dB):
    return 290*10**(Fa_dB/10)
Fa_rural = 67.2 - 27.7*math.log10(137.9)
Fa_resid = 72.5 - 27.7*math.log10(137.9)
Fa_gal = 52.0 - 23.0*math.log10(137.9)
print(f"Ruido externo ITU-R P.372 a 137.9 MHz: galactico Fa={Fa_gal:.1f} dB ({T_ext(Fa_gal):.0f} K), rural Fa={Fa_rural:.1f} dB ({T_ext(Fa_rural):.0f} K), residencial Fa={Fa_resid:.1f} dB ({T_ext(Fa_resid):.0f} K)")
cases = {
 "A: RTL-SDR V4 sin LNA, 5 m RG-58 (NF 7 dB + 0.9 dB cable)": dict(NF=7.0, cable_before=0.9, cable_after=0.0, G_lna=0),
 "B: SAWbird+ NOAA en antena (NF 1.1 dB, G 41 dB) + RTL-SDR V4": dict(NF=1.1, cable_before=0.0, cable_after=0.9, G_lna=41),
}
G_ant = 2.0   # dBi V-dipolo hacia el satelite (valor tipico 1.5..2.2 hacia zenit; menor a baja elevacion)
L_pol = 3.0   # lineal vs RHCP
L_misc = 1.0  # apuntamiento, desadaptacion
SNR_req = 5.0 # umbral practico de enganche Viterbi (SatDump)
for env_name, Fa in [("rural", Fa_rural), ("residencial", Fa_resid)]:
    for cname, cp in cases.items():
        # temperatura de sistema referida a la entrada del primer elemento activo
        Lc = cp["cable_before"]
        T_a = T_ext(Fa)
        T_cable = 290*(10**(Lc/10)-1)
        T_rx = 290*(10**(cp["NF"]/10)-1)
        T_sys = T_a/10**(Lc/10) + T_cable + T_rx  # referida a la salida del cable (entrada del receptor)
        # senal: EIRP - FSPL + G - Lpol - Lmisc - Lcable_before
        print(f"\n-- Entorno {env_name} (Ta={T_a:.0f} K), caso {cname}: Tsys={T_sys:.0f} K")
        print("   el   dist(km)  FSPL(dB)  Pr(dBm)  C/N0(dBHz)  SNR_72k(dB)  margen nom  margen(-6dB)")
        for el in [5, 10, 15, 20, 30, 45, 60, 90]:
            d = slant(el)
            L = fspl(d)
            Pr = EIRP_nom - L + G_ant - L_pol - L_misc - Lc  # dBW
            CN0 = Pr - k_dBW - 10*math.log10(T_sys)
            SNR = CN0 - 10*math.log10(Rs)
            print(f"   {el:2d}   {d:7.0f}   {L:6.1f}   {Pr+30:6.1f}   {CN0:6.1f}      {SNR:5.1f}       {SNR-SNR_req:5.1f}      {SNR-6-SNR_req:5.1f}")

print("\n=== 4. Eb/N0 teorico requerido ===")
print("QPSK + conv (7,1/2) Viterbi soft + RS(255,223): Eb/N0 ~ 2.5-3 dB @ BER 1e-6 ; + 1.5-2 dB de perdidas de implementacion ~ 4.5 dB")
print("SNR en ancho de banda de simbolo (72 kHz) = Eb/N0 + 10log10(Rb_info/Rs) = Eb/N0 + 0 dB -> ~4.5-5 dB (coincide con umbral empirico de SatDump ~5 dB)")

print("\n=== 5. Perdidas de cable a 137.9 MHz (dB/m aprox.) ===")
for cab, per100 in [("RG-58", 16.0), ("RG-6 (75 ohm)", 6.8), ("RG-213", 7.2), ("LMR-400", 3.3)]:
    print(f"{cab}: {per100/100:.3f} dB/m -> 5 m = {per100*0.05:.2f} dB, 10 m = {per100*0.10:.2f} dB, 20 m = {per100*0.20:.2f} dB")

print("\n=== 6. Tasa de datos / archivo ===")
sr = 1.024e6
print(f"Grabacion baseband RTL-SDR a {sr/1e6} MS/s, 8 bits I/Q: {sr*2/1e6:.2f} MB/s -> pase de 12 min = {sr*2*720/1e6:.0f} MB")
print(f"Imagen LRPT: 1568 px/linea, 6.5 lineas/s aprox -> 12 min ~ {6.5*720:.0f} lineas; 3 canales")
