"""Mầm, LCDWiki ES3C40P. CadQuery 2.7. Units mm.
Assembly coordinates are X right, Y down, Z into screen, USB on left.
Run from a folder containing out/. Export STL in bed coordinates.
"""
import cadquery as cq, math, os
from math import sin,cos,radians
from cadquery import Workplane as WP
W,H,D=122,80,30
split=16.6
seat=7.4
pilot=2.10

pcb=[(i*52.105,j*26.52) for i in [-1,1] for j in [-1,1]]
lid=[(i*48.5,j*35) for i in [-1,1] for j in [-1,1]]
def rect(x,y,w,h,r,a,b):
 f=WP('XY',origin=(x,y,a)).box(w,h,b-a,centered=(True,True,False))
 if r:f=f.edges('|Z').fillet(r)
 return f
def cyl(x,y,d,a,b):
 return WP('XY',origin=(x,y,a)).circle(d/2).extrude(b-a)
def cone(x,y,d,e,a,b):
 return WP('XY').add(cq.Solid.makeCone(d/2,e/2,b-a,(x,y,a)))
def group(items):
 return cq.Compound.makeCompound([p.val() for p in items])
def outside(a,b,face):
 s=rect(0,0,W,H,10,a,b)
 s=s.faces(face+'Z').edges().chamfer(1.5)
 return s.faces(('>' if face=='<' else '<')+'Z').edges().chamfer(.48)
def faceplate():
 f=outside(0,split,'<').cut(rect(0,0,W-4.8,H-4.8,7.6,2,split+1))
 f=f.cut(rect(2.875,0,86.4,58.4,2,-1,3))
 # Taper the display window outward at 45 degrees
 f=f.edges(cq.selectors.BoxSelector((-42,-30,-.1),(47,30,.1))).chamfer(1.2)
 for x,y in pcb:
  f=f.union(cyl(x,y,6.5,1.7,seat)).cut(cyl(x,y,pilot,1.25,seat+1)).cut(cone(x,y,pilot,2.85,seat-.4,seat+.01))
 for x,y in lid:
  f=f.union(cyl(x,y,7.4,1.8,split)).cut(cyl(x,y,pilot,7.9,split+1)).cut(cone(x,y,pilot,2.95,split-.45,split+.01))
 # cutouts run to the seam so there is no roof to bridge
 f=f.cut(rect(-60,0,9,16.6,0,4.6,18).edges('|X and <Z').fillet(1.8))
 f=f.cut(rect(27,-39,22,8,0,6.7,18).edges('|Y and <Z').fillet(1.5))
 # Allow a speaker connector housing to extend past PCB edge
 f=f.cut(rect(-6.65,39,12,8,0,7,18).edges('|Y and <Z').fillet(1.3))
 # microphone tunnel to PCB, separated from glass edge
 mx,my=50.065,16.39
 f=f.union(cyl(mx,my,6.4,1.9,seat-.35).intersect(rect(52.4,my,9,9,0,1,7)))
 f=f.cut(cyl(mx,my,3.6,-1,8)).cut(cone(mx,my,5.65,3.6,-.01,1.015))
 # miniature sprout grille and echo slots on the left
 for cx,cy,ang in [(-53.7,-4.1,33),(-47.1,-5.25,-42)]:
  leaf=WP('XY').center(cx,cy).ellipse(3.55,1.75,rotation_angle=ang).extrude(3)
  f=f.cut(leaf)
 f=f.cut(rect(-50.1,.85,1.9,5.4,.94,-1,3))
 for i,w in enumerate([10,7,4]):f=f.cut(rect(-50.1,6.5+3.4*i,w,1.6,.79,-1,3))
 return f
# Assembly coordinates: +Y down, +Z toward rear. Mounting face Z=27.6
sx,sy,fx=42,-3,-8.25
posts=[(sx-7,sy-22),(sx+7,sy+22)]
def back():
 b=outside(split,D,'>').cut(rect(0,0,W-4.8,H-4.8,7.6,split-1,D-2.4))
 for x,y in lid:
  b=b.union(cyl(x,y,8.4,split,28)).cut(cyl(x,y,3.1,split-.1,31)).cut(cyl(x,y,5.95,27.6,31))
 # Mirrored V2 locating tabs, same seating plane and screw centres
 for x,y in [(36,-36),(36,36)]:
  b=b.union(rect(x,y,9,2.5,.45,14.5,28).faces('<Z').edges().chamfer(.35))
  b=b.union(rect(x,y+(1 if y>0 else -1)*1.4,9,2.2,.45,split,28))
 for y in [-27,26]:
  b=b.union(rect(57,y,2.5,6,.45,14.5,28).faces('<Z').edges().chamfer(.35))
  b=b.union(rect(58.4,y,2.2,6,.45,split,28))
 for y in [-13,14]:
  b=b.union(cyl(-52.15,y,6.6,15.5,28)).cut(cyl(-52.1,y,4.3,15.3,31)).cut(cone(-52.1,y,4.3,5.9,29.2,30))
 # Speaker 35 x 25 x 6.2, vertical. Walls are interrupted along all four edges.
 for i in (-1,1):
  for j in (-1,1):
   # extents [5,14.6] and [6,19.6]
   fence=rect(sx+i*9.8,sy+j*12.8,9.6,13.6,1.25,22.6,28)
   fence=fence.cut(rect(sx,sy,26,36,0,22,29)).faces('<Z').edges().chamfer(.3)
   b=b.union(fence)
 for x,y in posts:
  b=b.union(cyl(x,y,6.8,20.1,28)).cut(cyl(x,y,2.1,19.9,25.7)).cut(cone(x,y,2.95,2.1,20.09,20.56))
 for j in range(-4,5):
  length=[20,20,19.6,17.6,14.6][abs(j)]
  b=b.cut(rect(sx,sy+3.5*j,length,2.2,1.09,27,31))
 # Full rectangular top outlet and bottom air intake. Cable notch at lower seam.
 b=b.cut(rect(fx,-39,71.4,7,0,15,27.6))
 for i in range(7):
  b=b.cut(rect(-34.0+7.55*i,39,5.4,7,0,15,25.5).edges('|Y and >Z').fillet(1.25))
 b=b.cut(rect(23,39,7.8,7,0,15,24.2).edges('|Y and >Z').fillet(1.35))
 # stop shoulders, allow clearance for wires
 def rib(x,y,w,h):
  return rect(x,y,w,h,.45,22.4,28).faces('<Z').edges().chamfer(.24)
 for y in [-16,12]:
  b=b.union(rib(-44.85,y,1.8,12))
 for x in [-26.45,3.75]:
  b=b.union(rib(x,36.6,1.9,1.9))
 # Optional recessed cable ties
 for y in [-29,29]:
  b=b.cut(rect(fx,y,76.6,4.1,.7,28.9,31))
  for x in [fx-37,fx+37]:
   b=b.cut(rect(x,y,2.5,4.1,.68,26.5,31))
 # Swirl grille
 tools=[]
 for j in range(5):
  ri=6.1+j*3.95;ro=ri+2.35
  for i in range(6):
   start=60*i+j*5+6
   end=start+46
   def pt(r,a):return (fx+r*cos(radians(a)),r*sin(radians(a)))
   cut=(WP('XY',origin=(0,0,26)).moveTo(*pt(ri,start))
        .threePointArc(pt(ri,(start+end)/2),pt(ri,end)).lineTo(*pt(ro,end))
        .threePointArc(pt(ro,(start+end)/2),pt(ro,start)).close().extrude(5))
   tools.append(cut.edges('|Z').fillet(.82))
 b=b.cut(group(tools))
 # Shallow engraved pixel symbols, viewed from outside
 def mark(cx,cy,pattern,p):
  h=len(pattern); w=max(map(len,pattern))
  pieces=[]
  for j,row in enumerate(pattern):
   start=None
   for i,c in enumerate(row+'.'):
    if c=='#' and start is None:start=i
    if c!='#' and start is not None:
     pieces.append(rect(cx-((start+i)/2-w/2)*p,cy+(j+.5-h/2)*p,(i-start)*p+.05,p+.05,0,29.4,31))
     start=None
  tool=pieces[0].val().fuse(*[part.val() for part in pieces[1:]]).clean()
  return b.cut(tool)
 for cy,patt in [(-13,['####.','#...#','#...#','####.','#...#','#...#','####.']),(14,['####.','#...#','#...#','####.','#.#..','#..#.','#...#'])]:
  b=mark(-45.3,cy,patt,.85)
 return b
def strap():
 # Print flat on bed; center-to-center length follows diagonal boss spacing
 L=math.hypot(14,44)
 s=rect(0,0,7.4,L+7.4,3.65,0,2)
 for y in [-L/2,L/2]:
  s=s.cut(cyl(0,y,3.1,-1,3))
 return s.faces('>Z or <Z').edges().chamfer(.22)
def mountedStrap():
 return strap().rotate((0,0,0),(0,0,1),-math.degrees(math.atan2(7,22))).translate((sx,sy,18.1))
angle=radians(14)
def point(a,h):
 return (a*cos(angle)+h*sin(angle),12-a*sin(angle)+h*cos(angle))
def foot():
 # print flat on one side. a goes from face to back, h is height above bottom.
 p=[(-10,0),(-8,10),point(-5,7.2),point(-.35,7.2),point(-.35,0),point(30.35,0),point(30.35,17.5),point(35,17.5),(56,3),(56,0)]
 a=WP('XY').polyline(p).close().extrude(14)
 # inside corners remain sharp
 for pos in [p[0],p[1],p[2],p[3],p[6],p[7],p[8],p[9]]:
  a=a.edges(cq.selectors.NearestToPointSelector((*pos,7))).fillet(1.15)
 a=a.cut(WP('XY').center(40.6,8.1).circle(3.4).extrude(16))
 return a.faces('>Z or <Z').edges().chamfer(.55)
def emit(k,s):
 print(k, s.val().isValid(),len(s.solids().vals()),s.val().Volume(),flush=True)
 assert len(s.solids().vals())==1 and s.val().isValid()
 s.val().exportStl('out/'+k+'.stl',tolerance=.025,angularTolerance=.09,relative=False)
def build():
 os.makedirs("out",exist_ok=True)
 f=faceplate();emit('Mam_Mat_truoc',f)
 b=back();emit('Mam_V3_Nap_C698_3525',b.rotate((0,0,0),(1,0,0),180).translate((0,0,D)))
 b.val().exportBrep('back.brep')
 f.val().exportBrep('front.brep')
 t=foot();emit('Mam_Chan_de',t)
 assy=cq.Assembly(name='Mam')
 for p,name,color in [(f,'Front','#F4DFC0'),(b,'Rear','#3B766A')]:
  assy.add(p,name=name,color=cq.Color(color))
 for i,x in enumerate([-40,40]):
  # map foot axes to +Z, -Y, +X. Undo tilt in the case frame.
  c=t.translate((0,-12,-7)).rotate((0,0,0),(0,0,1),14).rotate((0,0,0),(0,1,0),-90).rotate((0,0,0),(0,0,1),180).translate((x,40,0))
  assy.add(c,name='Foot%d'%i,color=cq.Color('#D68744'))
  print('foot overlap',c.intersect(f).val().Volume(),c.intersect(b).val().Volume())
 emit('Mam_V3_Giu_3525',strap())
 bridge=mountedStrap()
 print("bridge overlap",bridge.intersect(b).val().Volume())
 assy.add(bridge,name='Speaker_bridge',color=cq.Color('#EBA956'))
 assert bridge.intersect(b).val().Volume()<1e-6
 cq.exporters.export(b,'out/Mam_V3_Nap_C698_3525.step')
 assy.export('out/Mam_V3_Box_C698_3525.step')
 print('shell overlap',f.intersect(b).val().Volume())
if __name__=='__main__': build()
