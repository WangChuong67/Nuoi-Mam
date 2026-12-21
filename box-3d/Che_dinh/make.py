"""Mầm Box V3 • C698 + 3525. CadQuery 2.7. All dimensions in mm.
Print axes X = box X, Y = depth from face, Z = downwards from visible cap surface.
"""
import cadquery as cq, math
from cadquery import Workplane as WP
t=1.6
tape=.2
x0=-8.25
def plate(x,y,w,h,r,lo,hi):
 a=WP('XY',origin=(x,y,lo)).box(w,h,hi-lo,centered=(True,True,False))
 if r: a=a.edges('|Z').fillet(r)
 return a
def sprout():
 # Debossed two leaves and stem, 0.4 deep
 a=[]
 for x,y,ang in [(33.9,22.3,-35),(38.0,23.1,38)]:
  a.append(WP('XY',origin=(x,y,-.1)).ellipse(2.38,1.13,rotation_angle=ang).extrude(.5))
 a += [plate(35.99,20.55,1.16,3.16,.55,-.1,.4),plate(36,18.07,5.2,1.0,.49,-.1,.4)]
 return a
def model(sd=True):
 p=WP('XY').polyline([(-50,14),(13,14),(13,4),(44,4),(44,28.4),(-50,28.4)]).close().extrude(t)
 p=p.edges('|Z').fillet(2.65).faces('<Z').edges().chamfer(.35)
 cuts=[]
 for i in range(-7,8):
  cuts.append(plate(x0+4.47*i,22.1,3.47,10.2,1.03,-.2,t+.1))
 if sd: cuts.append(plate(27,10.7,17.2,5.6,1.35,-.2,t+.1))
 p=p.cut(cq.Compound.makeCompound([c.val() for c in cuts]))
 for c in sprout():p=p.cut(c)
 for x in [x0-34.55,x0+34.55]:
  tab=plate(x,22.1,1.5,10.2,.45,t-.15,t+1.8).faces('>Z').edges().chamfer(.32)
  p=p.union(tab)
 return p
def mounted(s,adh=tape):
 return s.rotate((0,0,0),(1,0,0),-90).mirror('XY').translate((0,-40-t-adh,0))
def export(sd):
 n='Mam_V3_Che_dinh_'+('khe_SD' if sd else 'kin_SD')
 p=model(sd)
 assert p.val().isValid() and len(p.solids().vals())==1
 p.translate((50,-4,0)).val().exportStl(n+'.stl',tolerance=.018,angularTolerance=.09,relative=False)
 cq.exporters.export(p.translate((50,-4,0)),n+'.step')
 return p
if __name__=='__main__':
 for sd in [True,False]:
  p=export(sd)
  print(sd,p.val().Volume())
 print('Open cross section',15*(3.47*10.2-(4-math.pi)*1.03**2))
