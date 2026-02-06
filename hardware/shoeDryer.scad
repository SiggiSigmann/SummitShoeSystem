$fn=100;
angle=60;

/*
* fancy primitives
*/
module Ring(r){
    difference(){
        circle(r = r);
        circle(r = r-2);
    }
}

//2D shape of the pipe.
module StrongPipe(inner = 19, wall_thickness = 1){
    union(){
        difference(){
            circle(r = inner+wall_thickness, center = true);
            circle(r = inner, center = true);
        }
        square(size = [inner*2+wall_thickness, wall_thickness], center = true);
        rotate([0,0,90])
            square(size = [inner*2+wall_thickness, wall_thickness], center = true); 
    }
}

/*
* Fan parts
*/
module FanScrewCutout(){
    hole_r= 2.1;
    hole_offset=16;
    union() {
        translate([hole_offset,hole_offset,0]) circle(r=hole_r);
        translate([-hole_offset,hole_offset,0]) circle(r=hole_r);
        translate([hole_offset,-hole_offset,0]) circle(r=hole_r);
        translate([-hole_offset,-hole_offset,0]) circle(r=hole_r);
        circle(r=19);
    }
}
module Connectorplate(){
    difference() {
        square([40,40], center=true);
        FanScrewCutout();
    }
}

//The part directly over the fan. So wee need cutouts for air to go through
module FanCoverWithRingsForAir() {
    union() {
        circle(r = 5);
        Ring(r = 10);
        Ring(r = 16);
        square(size = [40,2], center = true);
        square(size = [2,40], center = true);
        rotate(a = [0,0,45]){
            square(size = [40,2], center = true);
            square(size = [2,40], center = true);
        };
    }
}


module TopPlate(){
    union(){
        difference() {
            square(size = [40, 120], center = true);
            union() {
                translate([0,40,0]) FanScrewCutout();
                translate([0,-40,0]) FanScrewCutout();
            }
        }
    
        translate([0,40,0]) FanCoverWithRingsForAir();
        translate([0,-40,0]) FanCoverWithRingsForAir();
    }
}

module ShoeDryer() {
    height=90;
    translate([0,0,-height]) 
    linear_extrude(height = height) 
    StrongPipe();
    rotate([90,0,0]) 
    translate([-30,0,0])
        rotate_extrude(angle=angle)
            translate([30,0,0])
                StrongPipe();
    translate([-30,0,0])                 
        rotate([0, -angle,0]) 
            translate([30,0,0])
                union(){
                    linear_extrude(height = 20) 
                        StrongPipe();
                    translate([0,0,20])     
                    linear_extrude(height = 2) 
                        Connectorplate();    
                }
            
}




translate([0,40,0]) ShoeDryer();
translate([0,-40,0]) ShoeDryer();

translate([-55,0,0])                 
    rotate([0, -angle,0]) 
        translate([42.5,0,0])
            linear_extrude(height = 2) 
                TopPlate();