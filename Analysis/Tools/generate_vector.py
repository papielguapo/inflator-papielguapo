import pathlib,struct,math,hashlib,json
r=pathlib.Path('.');sr=48000;frames=sr*8;data=bytearray();seed=123456789
for t in range(frames):
 sec=t/sr;seed=(1664525*seed+1013904223)&0xffffffff;noise=(seed/4294967296.0)*2-1
 if sec<.25:l=rr=0.0
 elif sec<1:l=.01*math.sin(2*math.pi*997*t/sr);rr=.01*math.sin(2*math.pi*1201*t/sr)
 elif sec<2:l=.8*math.sin(2*math.pi*997*t/sr);rr=.65*math.sin(2*math.pi*1201*t/sr)
 elif sec<2.2:l=rr=0.0
 elif sec<3:l=.7*math.sin(2*math.pi*997*t/sr);rr=-l
 elif sec<4:l=.95 if t%4800<12 else 0;rr=-l*.6
 elif sec<5:l=.8*math.sin(2*math.pi*997*t/sr);rr=.05*math.sin(2*math.pi*1201*t/sr)
 elif sec<6:l=.7*noise*math.exp(-(sec-5)*5);rr=l*.7
 elif sec<6.5:l=1.8*math.sin(2*math.pi*997*t/sr);rr=2.2*math.sin(2*math.pi*1201*t/sr)
 elif sec<7:l=.45 if t%2400<1200 else -.45;rr=-l*.5
 else:l=rr=0.0
 data+=struct.pack('<ff',l,rr)
p=r/'validation-input-48k-f32.raw';p.write_bytes(data);d={'input':p.name,'encoding':'little-endian float32 interleaved stereo','sample_rate':sr,'frames':frames,'sha256':hashlib.sha256(data).hexdigest(),'generator':'generate_vector.py','sections':['silence','low tones','high tones','silence','antiphase','impulses','channel asymmetry','decaying PRNG noise','over-unity tones','square changes','silence tail'],'original_identity':json.loads((r/'identity.json').read_text()),'controls_log':'runtime-controls.txt'};(r/'reference-manifest.json').write_text(json.dumps(d,indent=2));print(d['sha256'])
