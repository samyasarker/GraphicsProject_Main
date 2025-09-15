#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// --- Global variables for object positions and speeds ---
int flag =0;
bool sceneAIUB=true;
bool keyActiveAIUB=true;
bool areCloudsMoving = true;
float _moveCloudAIUB = 0.0f;
float _moveCloud2AIUB = 0.0f;
float _moveCarAIUB = 0.0f;
float carSpeedAIUB = 3.0f;

void handleKeypressAIUB(unsigned char key, int x, int y) {


    if (key == 'd' || key == 'D') {
        flag = 0;
    }
    else if (key == 'n' || key == 'N') {
        flag=1;
    }

    else if (key == 'a' || key == 'A') {
        areCloudsMoving = false;
    }
    else if (key == 'b' || key == 'B') {
        areCloudsMoving = true;
    }

    else if (key == '3') sceneAIUB = true; // Show scene objects
    else if (key == '4') sceneAIUB = false;


}

// --- Drawing Functions ---

void skyAIUB() {

    if (flag==0) glColor3ub(154, 198, 230);
    else glColor3ub(10, 15, 35);

    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(1900, 0);
    glVertex2f(1900, 1000);
    glVertex2f(0, 1000);
    glEnd();
}

void cloudDAIUB(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glColor3ub(230, 247, 249);

    // Circle 1
    glBegin(GL_POLYGON);
    for (int i = 0; i < 200; i++) {
        float A = (i * 2 * M_PI) / 200;
        float r = 36.188;
        glVertex2f(r * cos(A) + 100, r * sin(A) + 850);
    }
    glEnd();

    // Circle 2
    glBegin(GL_POLYGON);
    for (int i = 0; i < 200; i++) {
        float A = (i * 2 * M_PI) / 200;
        float r = 54.389;
        glVertex2f(r * cos(A) + 175.47, r * sin(A) + 862.55);
    }
    glEnd();

    // Circle 3
    glBegin(GL_POLYGON);
    for (int i = 0; i < 200; i++) {
        float A = (i * 2 * M_PI) / 200;
        float r = 37.263;
        glVertex2f(r * cos(A) + 240.35, r * sin(A) + 844.49);
    }
    glEnd();
    glPopMatrix();
}

void carAIUB() {
    // Car Body
    glColor3ub(224, 25, 25); // Red color
    glBegin(GL_POLYGON);
    glVertex2f(432.26, 183.32); glVertex2f(420, 180); glVertex2f(410.91, 174.45);
    glVertex2f(400.11, 166.68); glVertex2f(383.26, 154.63); glVertex2f(368.22, 145.67);
    glVertex2f(357.12, 138.00); glVertex2f(370.42, 139.64); glVertex2f(331.10, 138.42);
    glVertex2f(312.76, 136.86); glVertex2f(291.96, 134.84); glVertex2f(274.96, 131.94);
    glVertex2f(259.31, 126.12); glVertex2f(249.24, 119.86); glVertex2f(241.42, 111.34);
    glVertex2f(238.05, 103.83); glVertex2f(237.52, 92.48); glVertex2f(237.52, 79.85);
    glVertex2f(241.26, 75.37); glVertex2f(249.09, 74.29); glVertex2f(272.98, 74.10);
    glVertex2f(538.66, 74.31); glVertex2f(615.51, 79.20); glVertex2f(637.80, 82.00);
    glVertex2f(655.60, 84.34); glVertex2f(660.48, 94.10); glVertex2f(658.94, 107.21);
    glVertex2f(654.53, 117.79); glVertex2f(646.75, 118.96); glVertex2f(640.95, 123.92);
    glVertex2f(641.21, 132.65); glVertex2f(652.26, 131.88); glVertex2f(651.75, 144.22);
    glVertex2f(634.56, 147.73); glVertex2f(616.54, 148.59); glVertex2f(598.25, 158.12);
    glVertex2f(584.49, 165.00); glVertex2f(563.86, 175.32); glVertex2f(539.11, 183.00);
    glVertex2f(432.26, 183.32); glVertex2f(291.96, 134.84);
    glEnd();

    // Car Window
    glColor3ub(50, 84, 120); // Dark blue/grey color
    glBegin(GL_POLYGON);
    glVertex2f(451.26, 171.82); glVertex2f(432.82, 169.91); glVertex2f(419.47, 164.19);
    glVertex2f(406.13, 156.24); glVertex2f(393.41, 147.98); glVertex2f(383.24, 138.85);
    glVertex2f(410.70, 138.85); glVertex2f(441.83, 138.85); glVertex2f(520.31, 138.85);
    glVertex2f(556.27, 139.17); glVertex2f(556.39, 151.75); glVertex2f(537.07, 170.86);
    glVertex2f(527.54, 173.09); glVertex2f(450.57, 173.09);
    glEnd();
}

void drawFilledCircle(float cx, float cy, float r, int num_segments) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < num_segments; i++) {
        float theta = 2.0f * M_PI * float(i) / float(num_segments);
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        glVertex2f(x + cx, y + cy);
    }
    glEnd();
}


// --- Update Functions for Animation ---

void updateCloudAIUB(int value) {
    if (areCloudsMoving) { // MODIFIED: Only move if flag is true
        _moveCloudAIUB -= 1.0f;
        if (_moveCloudAIUB < -2200.0f) {
            _moveCloudAIUB = 1900.0f;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(20, updateCloudAIUB, 0);
}

void updateCloud2AIUB(int value) {
    if (areCloudsMoving) { // MODIFIED: Only move if flag is true
        _moveCloud2AIUB -= 0.5f;
        if (_moveCloud2AIUB < -2200.0f) {
            _moveCloud2AIUB = 1900.0f;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(20, updateCloud2AIUB, 0);
}

void updateCarAIUB(int value) {
    _moveCarAIUB += carSpeedAIUB;
    if (_moveCarAIUB > 1900.0f) {
        _moveCarAIUB = -700.0f; // Reset car off-screen to the left
    }
    glutPostRedisplay();
    glutTimerFunc(16, updateCarAIUB, 0); // ~60 FPS
}


// --- Main Display Function ---
// All drawing code must be in here!
void displayAIUB() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity(); // Reset transformations

    // Draw static background elements first
    skyAIUB();

    // --- Draw MOVING elements ---

    // Draw Clouds with translation

    if(sceneAIUB==true){

        glPushMatrix();
    glTranslatef(_moveCloudAIUB, 0, 0);
    cloudDAIUB(0, 0, 0); // Cloud 1 at original position
    glPopMatrix();

    glPushMatrix();
    glTranslatef(_moveCloud2AIUB, 0, 0);
    cloudDAIUB(1093, -60, 0); // Cloud 2 at its original position
    glPopMatrix();


    // --- Draw STATIC foreground elements ---
    glBegin(GL_POLYGON);
    glColor3f(93/255.0f,139/255.0f,163/255.0f);
    glVertex2f(699.308490177885,806.8354430873828);
    glVertex2f(915.6574500186609,781.0291129102965);
    glVertex2f(878.2093024491795,285.762912528562);
    glVertex2f(599.7819927428801,292.1327817555942);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(93/255.0f,139/255.0f,163/255.0f);
    glVertex2f(902.8744201315917,603.1757112647553);
    glVertex2f(1038.0863054992801,611.448168386407);
    glVertex2f(1034.07761324511,292.6037896779264);
    glVertex2f(878.2093024491795,285.762912528562);
    glEnd();

    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glColor3f(78/255.0f,124/255.0f,148/255.0f);
    glVertex2f(720,800);
    glVertex2f(627.6902095309846,299.9423863207009);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(78/255.0f,124/255.0f,148/255.0f);
    glVertex2f(652.8272809236743,302.8242251659819);
    glVertex2f(739.2832055803606,796.1143386365796);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(78/255.0f,124/255.0f,148/255.0f);
    glVertex2f(759.4182103159613,792.6863832254974);
    glVertex2f(676.2574266084137,287.8721063266768);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(78/255.0f,124/255.0f,148/255.0f);
    glVertex2f(699.7177237557632,286.4471916266741);
    glVertex2f(779.126606371153,788.0160819604365);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(78/255.0f,124/255.0f,148/255.0f);
    glVertex2f(800.5789643874458,785.0565028325227);
    glVertex2f(727.7371470141321,287.464486412642);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(78/255.0f,124/255.0f,148/255.0f);
    glVertex2f(818.9192132070112,782.5555598116728);
    glVertex2f(753.0380753404426,285.6736546814208);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(78/255.0f,124/255.0f,148/255.0f);
    glVertex2f(779.2384514657093,285.346149979855);
    glVertex2f(840,780);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(78/255.0f,124/255.0f,148/255.0f);
    glVertex2f(804.1968207179193,286.2426776353387);
    glVertex2f(860,780);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(78/255.0f,124/255.0f,148/255.0f);
    glVertex2f(878.4543624148258,779.8949629953651);
    glVertex2f(828.0056690404858,285.3412216853724);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(78/255.0f,124/255.0f,148/255.0f);
    glVertex2f(854.424771801626,285.3412216853724);
    glVertex2f(900,780);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(78/255.0f,124/255.0f,148/255.0f);
    glVertex2f(878.2093024491795,285.762912528562);
    glVertex2f(915.6574500186609,781.0291129102965);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(78/255.0f,124/255.0f,148/255.0f);
    glVertex2f(922.7993740014301,602.0564303520603);
    glVertex2f(899.5669002668236,288.3627318598568);
    glEnd();

    //L

    glBegin(GL_LINES);
    glColor3f(78/255.0f,124/255.0f,148/255.0f);
    glVertex2f(941.5404684238987,602.6325098668221);
    glVertex2f(923.8538760640869,286.2606391986813);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(78/255.0f,124/255.0f,148/255.0f);
    glVertex2f(947.2377473610231,287.2841090047493);
    glVertex2f(962.5428132655409,603.2061673105333);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(78/255.0f,124/255.0f,148/255.0f);
    glVertex2f(983.4713341197773,605.2579830805564);
    glVertex2f(970.6217416268462,287.9150569248468);
    glEnd();
    //L
    glBegin(GL_LINES);
    glColor3f(78/255.0f,124/255.0f,148/255.0f);
    glVertex2f(902.8744201315917,603.1757112647553);
    glVertex2f(878.2093024491795,285.762912528562);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(78/255.0f,124/255.0f,148/255.0f);
    glVertex2f(993.5176138417057,289.7069077938359);
    glVertex2f(1001.8289676658628,605.9487303969444);
    glEnd();


    glBegin(GL_LINES);
    glColor3f(78/255.0f,124/255.0f,148/255.0f);
    glVertex2f(1020.8111900314972,608.80731621961);
    glVertex2f(1014.934789764964,291.0678813852317);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(78/255.0f,124/255.0f,148/255.0f);
    glVertex2f(1038.0863054992801,611.448168386407);
    glVertex2f(1034.07761324511,292.6037896779264);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(205/255.0f,201/255.0f,193/255.0f);
    glVertex2f(596.4318126357418,754.6359591676472);
    glVertex2f(629.232413235822,787.4365597677281);
    glVertex2f(626.0323546406922,764.2361349530368);
    glVertex2f(594.8317833381769,742.6357394359104);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(205/255.0f,201/255.0f,193/255.0f);
    glVertex2f(594.8317833381769,742.6357394359104);
    glVertex2f(626.0323546406922,764.2361349530368);
    glVertex2f(694.1441352682308,820.9800246993551);
    glVertex2f(623.2503705272203,459.9991683601118);
    glVertex2f(574.6507945910814,464.7534747016906);
    glVertex2f(523.4099373540654,440.9819429937962);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(205/255.0f,201/255.0f,193/255.0f);
    glVertex2f(698.0601472218125,828.8829170273533);
    glVertex2f(729.6934752933844, 821.631688877412);
    glVertex2f(762.9816835391034, 815.1804857290168);
    glVertex2f(797.7221165430682, 807.7110081152933);
    glVertex2f(831.8432502349402, 802.629137139908);
    glVertex2f(866.4613828388012, 800.9058861043603);
    glVertex2f(889.5567533485726, 800.0080891636682);
    glVertex2f(912.84318337448, 800.0080891636682);
    glVertex2f(934.6966023218699, 801.4411002421855);
    glVertex2f(936.3197641008992, 783.7603420148665);
    glVertex2f(915.6574500186609, 781.0291129102965);
    glVertex2f(900, 780);
    glVertex2f(878.4543624148258, 779.8949629953651);
    glVertex2f(840, 780);
    glVertex2f(818.9192132070112, 782.5555598116728);
    glVertex2f(800.5789643874458, 785.0565028325227);
    glVertex2f(779.5725773452639, 789.0774812055472);
    glVertex2f(759.4182103159613, 792.6863832254974);
    glVertex2f(739.2832055803606, 796.1143386365796);
    glVertex2f(720, 800);
    glVertex2f(693.8386826429154, 809.2832600539025);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(205/255.0f,201/255.0f,193/255.0f);
    glVertex2f(693.8386826429154, 809.2832600539025);
    glVertex2f(699.308490177885, 806.8354430873828);
    glVertex2f(599.7819927428801, 292.1327817555942);
    glVertex2f(591.0754435291336, 287.8729823123228);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(85/255.0f,89/255.0f,88/255.0f);
    glVertex2f(696.8038215839285, 828.8944864525369);
    glVertex2f(591.0754435291336, 287.8729823123228);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(205/255.0f,201/255.0f,193/255.0f);
    glVertex2f(915.6574500186609, 781.0291129102965);
    glVertex2f(936.3197641008992, 783.7603420148665);
    glVertex2f(1016.1431183656038, 747.3332979593071);
    glVertex2f(1015.2990439217949, 712.7262457631421);
    glVertex2f(1012.7668205903683, 661.237704690799);
    glVertex2f(1012.7668205903683, 648.5765880336654);
    glVertex2f(929.6254878751953, 649.8426996993788);
    glVertex2f(905.5693662266427, 651.9528858089011);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(205/255.0f,201/255.0f,193/255.0f);
    glVertex2f(905.5693662266427, 651.9528858089011);
    glVertex2f(929.6254878751953, 649.8426996993788);
    glVertex2f(943.5527161980416, 623.2543547193984);
    glVertex2f(1058.5332051341504, 632.4734295136997);
    glVertex2f(1059.9715510306328, 614.7920050307555);
    glVertex2f(1038.0863054992801, 611.448168386407);
    glVertex2f(1020.8111900314972, 608.80731621961);
    glVertex2f(1001.8289676658628, 605.9487303969444);
    glVertex2f(962.5428132655409, 603.2061673105333);
    glVertex2f(942.9764238404861, 603.0571739943357);
    glVertex2f(902.8744201315917, 603.1757112647553);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(156/255.0f,156/255.0f,146/255.0f);
    glVertex2f(929.6254878751953, 649.8426996993788);
    glVertex2f(1013.2643991950068, 647.4527343179046);
    glVertex2f(1029.626940701818, 644.5643722065919);
    glVertex2f(1058.5332051341504, 632.4734295136997);
    glVertex2f(943.5527161980416, 623.2543547193984);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(205/255.0f,201/255.0f,193/255.0f);
    glVertex2f(1058.5332051341504, 632.4734295136997);
    glVertex2f(1060.2973596198747, 476.1775530779521);
    glVertex2f(1577.0551953157476, 368.6167649980492);
    glVertex2f(1576.7927735034223, 381.0590729229036);
    glVertex2f(1602.3607741634614, 383.3068092446654);
    glVertex2f(1574.7076765371576, 393.7287927205032);
    glVertex2f(1561.0586192510905, 455.7963056214841);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(205/255.0f,201/255.0f,193/255.0f);
    glVertex2f(1016.1431183656038, 747.3332979593071);
    glVertex2f(1012.405733965611, 647.5631455263712);
    glVertex2f(1029.626940701818, 644.5643722065919);
    glVertex2f(1058.5332051341504, 632.4734295136997);
    glVertex2f(1488.5612498988735, 482.8747124495852);
    glVertex2f(1475.1466990171843, 559.2700602108193);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(205/255.0f,201/255.0f,193/255.0f);
    glVertex2f(1038.0863054992801, 611.448168386407);
    glVertex2f(1059.9715510306328, 614.7920050307555);
    glVertex2f(1060.2973596198747, 476.1775530779521);
    glVertex2f(1108.1625095049415, 481.875785207127);
    glVertex2f(1109.9333829855918, 295.6398615770709);
    glVertex2f(1034.07761324511, 292.6037896779264);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(205/255.0f,201/255.0f,193/255.0f);
    glVertex2f(1108.1625095049415, 481.875785207127);
    glVertex2f(1109.9333829855918, 295.6398615770709);
    glVertex2f(1629.9755627139045, 249.4842982797509);
    glVertex2f(1608.0283599108243, 359.9225433573254);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(205/255.0f,201/255.0f,193/255.0f); //gray wall
    glVertex2f(1110.6308007494722, 294.5179820923287);
    glVertex2f(1110.8973649063657, 275.6653330030387);
    glVertex2f(1632.0047106715358, 237.2617147712398);
    glVertex2f(1629.9755627139045, 249.4842982797509);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(119/255.0f,138/255.0f,149/255.0f);
    glVertex2f(934.6966023218699, 801.4411002421855);
    glVertex2f(981.842331667098, 835.3588740533498);
    glVertex2f(1272.8579606491987, 691.4225298317657);
    glVertex2f(1240.6456844593342, 676.3024818242776);
    glVertex2f(1238.892635414988, 667.5372366025455);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(205/255.0f,201/255.0f,193/255.0f);
    glVertex2f(934.6966023218699, 801.4411002421855);
    glVertex2f(936.3197641008992, 783.7603420148665);
    glVertex2f(1016.1431183656038, 747.3332979593071);
    glVertex2f(1477.1479529056421, 550.3118008760126);
    glVertex2f(1475.1466990171843, 559.2700602108193);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(103/255.0f,105/255.0f,101/255.0f);
    glVertex2f(1016.1431183656038, 747.3332979593071);
    glVertex2f(1015.2990439217949, 712.7262457631421);
    glVertex2f(1476.1809044727527, 527.8452914849591);
    glVertex2f(1473.2452394819957, 550.2821596286024);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(97/255.0f,129/255.0f,150/255.0f);
    glVertex2f(1015.1452895881097, 701.9224877811951);
    glVertex2f(1013.8846712089313, 682.8031090303227);
    glVertex2f(1479.111864133827, 505.3734156496294);
    glVertex2f(1477.651304737425, 518.7585168881865);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(97/255.0f,129/255.0f,150/255.0f);
    glVertex2f(1012.7668205903683, 661.237704690799);
    glVertex2f(1012.405733965611, 647.5631455263712);
    glVertex2f(1029.626940701818, 644.5643722065919);
    glVertex2f(1058.5332051341504, 632.4734295136997);
    glVertex2f(1480.8469762198204, 485.0042487365267);
    glVertex2f(1480.2528920937252, 493.321426501859);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(97/255.0f,129/255.0f,150/255.0f);
    glVertex2f(1086.4603406355934, 599.6597069137586);
    glVertex2f(1085.81528016793, 574.9323889866633);
    glVertex2f(1559.9284862073027, 427.6851156901374);
    glVertex2f(1557.504786171781, 443.2660444899197);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(97/255.0f,129/255.0f,150/255.0f);
    glVertex2f(1088.9942688362073, 548.1972662151701);
    glVertex2f(1088.1487950530116, 523.3635940822212);
    glVertex2f(1566.4945925441173, 396.6789647110678);
    glVertex2f(1564.2231764328349, 410.3074613787628);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(97/255.0f,129/255.0f,150/255.0f);
    glVertex2f(1088.4337038301244, 498.3414310821734);
    glVertex2f(1086.854009636278, 480.0169784335564);
    glVertex2f(1108.1625095049415, 481.875785207127);
    glVertex2f(1570, 370);
    glVertex2f(1570.2885974407816, 378.1745918119938);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(97/255.0f,129/255.0f,150/255.0f);
    glVertex2f(1120.7414419263498, 452.0561570109317);
    glVertex2f(1120, 420);
    glVertex2f(1607.69994259924, 327.1215314885948);
    glVertex2f(1603.000953537536, 347.544060872156);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(97/255.0f,129/255.0f,150/255.0f);
    glVertex2f(1121.0202823493325, 392.3472266256287);
    glVertex2f(1120.7366728471438, 358.5976958651688);
    glVertex2f(1614.896453232621, 290.5944553024881);
    glVertex2f(1612.1183413684691, 309.6025891098438);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(97/255.0f,129/255.0f,150/255.0f); //sky glass
    glVertex2f(1122.3427509557519, 329.5990171501724);
    glVertex2f(1123.0509375356137, 293.4815015772082);
    glVertex2f(1624.5532152690757, 250.4769768837924);
    glVertex2f(1619.5124600887798, 271.6739986676018);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(97/255.0f,129/255.0f,150/255.0f);
    glVertex2f(1122.3427509557519, 329.5990171501724);
    glVertex2f(1123.0509375356137, 293.4815015772082);
    glVertex2f(1624.5532152690757, 250.4769768837924);
    glVertex2f(1619.5124600887798, 271.6739986676018);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(205/255.0f,201/255.0f,193/255.0f); //gray wall
    glVertex2f(753.0380753404426, 285.6736546814208);
    glVertex2f(804.1968207179193, 286.2426776353387);
    glVertex2f(854.424771801626, 285.3412216853724);
    glVertex2f(923.8538760640869, 286.2606391986813);
    glVertex2f(970.6217416268462, 287.9150569248468);
    glVertex2f(1014.934789764964, 291.0678813852317);
    glVertex2f(1034.07761324511, 292.6037896779264);
    glVertex2f(1110.6308007494722, 294.5179820923287);
    glVertex2f(1110.8973649063657, 275.6653330030387);
    glVertex2f(1028.7448549791081, 270.5101395667808);
    glVertex2f(941.5774265159703, 267.7282003605102);
    glVertex2f(912.9694164308584, 266.4500787219117);
    glVertex2f(855.0556910155414, 264.5667055376736);
    glVertex2f(823.8560184328527, 263.2341277768284);
    glVertex2f(802.9466945357201, 264.0527256939903);
    glEnd();

    //tree
    glBegin(GL_POLYGON);
    glColor3f(112/255.0f,160/255.0f,60/255.0f);//tree
    glVertex2f(284.971429378146, 342.8988539727709);
    glVertex2f(286.7982565696541, 348.1499819266408);
    glVertex2f(292.3319634615488, 354.3492153735632);
    glVertex2f(301.1651666310744, 355.4640452306369);
    glVertex2f(303.7263976752161, 355.8669286989373);
    glVertex2f(303.5825765600927, 359.183431627836);
    glVertex2f(302.9394493236177, 363.9828675205899);
    glVertex2f(303.575103879987, 369.8308894391872);
    glVertex2f(306.2448530167378, 376.8230895592491);
    glVertex2f(311.3300894676916, 383.052504211668);
    glVertex2f(316.9238495637408, 388.2648715738959);
    glVertex2f(324.0431805950761, 392.9687152910285);
    glVertex2f(332.1795589166023, 394.4942862263147);
    glVertex2f(339.8056250880923, 393.3591670060562);
    glVertex2f(345.0197809552607, 390.6803588880991);
    glVertex2f(286.7982565696541, 348.1499819266408);
    glVertex2f(357.7328720826452, 403.1391881929368);
    glVertex2f(364.9793340252545, 406.444591886057);
    glVertex2f(371.2091893937179, 408.2505625976503);
    glVertex2f(377.545793170434, 409.2056090869188);
    glVertex2f(385, 410);
    glVertex2f(392.4366210890419, 410.2851062104921);
    glVertex2f(400, 410);
    glVertex2f(405.1873272072068, 408.8296389894275);
    glVertex2f(411.8652935884578, 406.2263639594482);
    glVertex2f(419.109189324052, 402.9439737042569);
    glVertex2f(425.0905743735507, 400.4754594966768);
    glVertex2f(429.4415281569511, 396.7316155435181);
    glVertex2f(432.0293238311414, 394.2191004807019);
    glVertex2f(435.6873811194648, 388.9352399531234);
    glVertex2f(437.3131843587196, 384.8707318549862);
    glVertex2f(437.9443494187265, 381.8868173172412);
    glVertex2f(438.2599319487298, 378.8361861938752);//M7
    glVertex2f(444.1903938842399, 380.0478944963626);
    glVertex2f(451.2022088425063, 380.7859802814434);
    glVertex2f(455.9997664455307, 379.6788516038223);
    glVertex2f(460.5205418791499, 377.5568549717152);
    glVertex2f(463.0115814037971, 374.9735547239326);
    glVertex2f(464.026449358283, 371.2831257985289);
    glVertex2f(464.026449358283, 367.8694790425305);
    glVertex2f(463.7496671888778, 364.363571563397);
    glVertex2f(463.8419279120129, 359.6582746835073);
    glVertex2f(467.9936604530917, 359.4737532372372);
    glVertex2f(472.6989573329809, 359.0124496215617);
    glVertex2f(477.8373360843764, 357.3653479504949);
    glVertex2f(482.5501042030637, 355.4500989770277);
    glVertex2f(486.9579865944415, 351.4576538701114);
    glVertex2f(490.5702314543048, 347.7278884254508);
    glVertex2f(493.2422610062645, 343.0518367095208);
    glVertex2f(494.8009449115744, 337.7077776056009);
    glVertex2f(496.4709633815492, 331.4730419843609);
    glVertex2f(497.4167655767424, 325.5733592320667);
    glVertex2f(497.834046612226, 318.8968626643294);
    glVertex2f(496.895164282388, 311.5944445433668);
    glVertex2f(495.017399622712, 306.1697910820802);
    glVertex2f(493.1900858723887, 301.6901727176714);
    glVertex2f(489.7571000581506, 297.112852986869);
    glVertex2f(486.5693275163581, 293.1894459395573);
    glVertex2f(482.8911284296744, 290.0016733977645);
    glVertex2f(478.9800107630477, 287.1179392755319);
    glVertex2f(475.4717510790034, 285.3638094335094);
    glVertex2f(470.5382608983164, 283.3904133612344);
    glVertex2f(465.2758713722502, 281.1977510587066);
    glVertex2f(460, 280);
    glVertex2f(454.4221929747388, 280.1014199074427);
    glVertex2f(448.392371642788, 279.6628874469372);
    glVertex2f(440, 280);
    glVertex2f(437.9547405464498, 274.8218753215229);
    glVertex2f(434.0566854513285, 269.3984943196145);
    glVertex2f(430.3281110125168, 265.5004392244929);
    glVertex2f(422.8709621348934, 260.4160195352038);
    glVertex2f(415.9222552261989, 255.670561158534);
    glVertex2f(406.9397804417889, 250.2471801566256);
    glVertex2f(397.957305657379, 246.5186057178136);
    glVertex2f(392.7034053117806, 244.6543184984075);
    glVertex2f(386.0936597157053, 243.8069152168594);
    glVertex2f(379.3144334633204, 243.1289925916208);
    glVertex2f(372.8741685235548, 244.4848378420979);
    glVertex2f(360, 240);
    glVertex2f(355.1869580746838, 239.6483372993291);
    glVertex2f(350.38600441416, 238.6376102129029);
    glVertex2f(344.0689601239972, 238.8902919845095);
    glVertex2f(340, 240);
    glVertex2f(335.3514390035724, 240.9117461573618);
    glVertex2f(332.1929168584909, 244.5756318456566);
    glVertex2f(328.9080538276062, 248.1131766481481);
    glVertex2f(327.5183040837704, 253.5458347376886);
    glVertex2f(324.865145481902, 253.0404711944755);
    glVertex2f(321.2012597936075, 251.9034032222461);
    glVertex2f(316.5266470188869, 251.6507214506396);
    glVertex2f(311.9783751299697, 252.1560849938527);
    glVertex2f(307.1774214694459, 252.6614485370657);
    glVertex2f(302.8211641354183, 254.0331894041504);
    glVertex2f(297.081091892911, 257.3132306855835);
    glVertex2f(293.449617617039, 260.5932719670165);
    glVertex2f(290.8783823564638, 265.1449943594946);
    glVertex2f(290, 270);
    glVertex2f(286.6533616191188, 271.2116577823841);
    glVertex2f(281.246029035567, 273.0580640304262);
    glVertex2f(275.5749241308664, 276.7508765265107);
    glVertex2f(271.3545669924845, 280.7074613437441);
    glVertex2f(267.1342098541026, 286.9061108907429);
    glVertex2f(265.8153482483582, 293.1047604377418);
    glVertex2f(267.0023236935281, 299.3034099847407);
    glVertex2f(269.112502262719, 304.0513117654207);
    glVertex2f(265.0240312849116, 305.8977180134629);////
    glVertex2f(261.3312187888275, 309.0629858672496);
    glVertex2f(258.9572678984877, 313.2833430056318);
    glVertex2f(258.3907553235728, 318.2655690861598);
    glVertex2f(259.3729588494317, 323.76590883097);
    glVertex2f(261.1409251959777, 329.0698078706084);
    glVertex2f(265.5608410623427, 334.3737069102468);
    glVertex2f(269.5878755183642, 338.2043006610968);
    glVertex2f(274.6953338528304, 340.6598094757442);
    glVertex2f(280.7849957131555, 342.6242165274622);
    glVertex2f(284.971429378146, 342.8988539727709); //R7
    glVertex2f(286.7982565696541, 348.1499819266408);
    glVertex2f(292.3319634615488, 354.3492153735632);
    glVertex2f(301.1651666310744, 355.4640452306369);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(57/255.0f,110/255.0f,59/255.0f); //dark green wall
    glVertex2f(0,207.5);
    glVertex2f(0, 149.4644307329326);
    glVertex2f(509.9015390506406, 161.4646798090969);
    glVertex2f(1259.9101013242653, 164.7617309437913);
    glVertex2f(1211.8256291306145, 192.6532902528309);
    glVertex2f(507.1906056372875, 207.2264263665997);
    glVertex2f(209.1393019853521, 207.4832144793435);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(205/255.0f,201/255.0f,193/255.0f);  //gray wall
    glVertex2f(500.2314272819123, 336.5238445108435);
    glVertex2f(522.7078882643259, 441.2316854660308);
    glVertex2f(540.6333390672844, 450.3817365198735);
    glVertex2f(574.6507945910814, 464.7534747016906);
    glVertex2f(623.2503705272203, 459.9991683601118);
    glVertex2f(583.3368092489957, 259.5894387494505);
    glVertex2f(524.408895966735, 271.3024974518161);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(123/255.0f,124/255.0f,114/255.0f); //dark gray wall ===
    glVertex2f(941.5774265159703, 267.7282003605102);
    glVertex2f(1065.8746834363094, 227.2958670819677);
    glVertex2f(1066.8111124435247, 197.3301388510702);
    glVertex2f(1115.9736353223348, 196.8619243474624);
    glVertex2f(1110.8973649063657, 275.6653330030387);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(123/255.0f,124/255.0f,114/255.0f); //dark gray wall
    glVertex2f(1110.8973649063657, 275.6653330030387);
    glVertex2f(1112.6498260179656, 249.1692632993058);
    glVertex2f(1210.0960055770438, 242.4677449020543);
    glVertex2f(1209.2903171319635, 254.150227355718);
    glVertex2f(1619.5861993718731, 228.8740671375983);
    glVertex2f(1618.0391668406432, 236.6092297937488);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(205/255.0f,201/255.0f,193/255.0f);  //gray wall
    glVertex2f(941.5774265159703, 267.7282003605102);
    glVertex2f(936.1501798204748, 198.423154780989);
    glVertex2f(1115.9736353223348, 196.8619243474624);
    glVertex2f(941.5774265159703, 267.7282003605102);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(205/255.0f,201/255.0f,193/255.0f);  //gray wall
    glVertex2f(1112.6498260179656, 249.1692632993058);
    glVertex2f(1115.9736353223348, 196.8619243474624);
    glVertex2f(1211.8256291306145, 192.6532902528309);
    glVertex2f(1210.0960055770438, 242.4677449020543);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(205/255.0f,201/255.0f,193/255.0f);  //gray wall
    glVertex2f(1209.2903171319635, 254.150227355718);
    glVertex2f(1212.6110925335456, 170.6894281220915);
    glVertex2f(1288.7428557799515, 169.5317467121298);
    glVertex2f(1389.3957187208212, 171.9437995968982);
    glVertex2f(1471.934857892776, 173.5242525978218);
    glVertex2f(1516.2801721677774, 176.0416721854859);
    glVertex2f(1591.174650869118, 178.8967681402078);
    glVertex2f(1632.7243097108271, 182.4874793981337);
    glVertex2f(1619.5861993718731, 228.8740671375983);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(76/255.0f,113/255.0f,136/255.0f);  //sky glass gate
    glVertex2f(1211.4977209098, 249.042772791827);
    glVertex2f(1212.6110925335456, 170.6894281220915);
    glVertex2f(1288.717294868905, 172.7793051890303);
    glVertex2f(1389.3957187208212, 171.9437995968982);
    glVertex2f(1470.0590342047697, 173.6650132383364);
    glVertex2f(1458.7217689880513, 236.3418957698845);
    glEnd();

    glLineWidth(5.0);
    glBegin(GL_LINES);
    glColor3f(52/255.0f,58/255.0f,57/255.0f);
    glVertex2f(1209.4421043379891, 250.3309071390209);
    glVertex2f(1458.6094119663396, 235.1845617797097);
    glEnd();

    glLineWidth(6.0);
    glBegin(GL_LINES);
    glColor3f(52/255.0f,58/255.0f,57/255.0f);
    glVertex2f(1278.0575035566405, 246.3443891511135);
    glVertex2f(1281.4832609254083, 174.371238069301);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(52/255.0f,58/255.0f,57/255.0f);
    glVertex2f(1374.1803682008074, 241.8001825236402);
    glVertex2f(1379.8575997706912, 172.1923867537558);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(52/255.0f,58/255.0f,57/255.0f);
    glVertex2f(1449.6073064655, 237.0451199946926);
    glVertex2f(1458.719462388937, 172.8550438229197);
    glEnd();

    glLineWidth(3.0);
    glBegin(GL_LINES);
    glColor3f(52/255.0f,58/255.0f,57/255.0f);
    glVertex2f(1209.4421043379891, 250.3309071390209);
    glVertex2f(1212.6110925335456, 170.6894281220915);
    glEnd();

    glLineWidth(6.0);
    glBegin(GL_LINES);
    glColor3f(133/255.0f,77/255.0f,74/255.0f); //red gate line
    glVertex2f(1285.7550905744004, 248.7060633055268);
    glVertex2f(1288.9680098881493, 174.6634796048785);
    glEnd();

    glLineWidth(6.0);
    glBegin(GL_LINES);
    glColor3f(133/255.0f,77/255.0f,74/255.0f); //red gate line
    glVertex2f(1383.0064746057228, 242.1663823836802);
    glVertex2f(1388.4056833966742, 172.4044482734713);
    glEnd();

    glLineWidth(6.0);
    glBegin(GL_LINES);
    glColor3f(133/255.0f,77/255.0f,74/255.0f); //red gate line
    glVertex2f(1458.3513195763755, 237.8218943376864);
    glVertex2f(1467.0602192676367, 172.764864710386);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(205/255.0f,201/255.0f,193/255.0f);  //gray wall
    glVertex2f(599.7819927428801, 292.1327817555942);
    glVertex2f(583.3368092489957, 259.5894387494505);
    glVertex2f(798.0709401951007, 263.321448992151);
    glVertex2f(766.8431823693568, 284.4545142573526);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(1,1,1);
    glVertex2f(681.5718656335001, 253.7434666113164);
    glVertex2f(695.0640295925122, 250.9547140753215);
    glVertex2f(704.9349168595188, 339.1539292157718);
    glVertex2f(690.6942142028747, 338.9348414825926);
    glEnd();

    glLineWidth(3.0);
    glBegin(GL_LINES);
    glColor3f(1,1,1);
    glVertex2f(692.4953089989716, 338.2304205648952);
    glVertex2f(553.1018344329374, 265.2446237696378);
    glEnd();


    glBegin(GL_LINES);
    glColor3f(1,1,1);
    glVertex2f(692.4953089989716, 338.2304205648952);
    glVertex2f(532.5449360520045, 300.3935493107065);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(1,1,1);
    glVertex2f(692.4953089989716, 338.2304205648952);
    glVertex2f(509.0863939712744, 314.6938198356606);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(1,1,1);
    glVertex2f(692.4953089989716, 338.2304205648952);
    glVertex2f(497.7399061598427, 333.7320085867937);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(1,1,1);
    glVertex2f(704.4227169903781, 337.0185258908913);
    glVertex2f(818.2730021377596, 251.1643021317672);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(1,1,1);
    glVertex2f(704.4227169903781, 337.0185258908913);
    glVertex2f(881.7927498138012, 276.915551189625);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(1,1,1);
    glVertex2f(704.4227169903781, 337.0185258908913);
    glVertex2f(937.7391524903411, 284.7533342751754);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(1,1,1);
    glVertex2f(937.7391524903411, 284.7533342751754);
    glVertex2f(938.6054263845241, 247.7923147900283);
    glEnd();


    glBegin(GL_POLYGON);
    glColor3f(158/255.0f,159/255.0f,159/255.0f);  //footpath
    glVertex2f(0, 120);
    glVertex2f(0, 160.5868100991294);
    glVertex2f(1066.1311569513327, 164.7286075217832);
    glVertex2f(1212.6110925335456, 170.6894281220915);
    glVertex2f(1288.9680098881493, 174.6634796048785);
    glVertex2f(1388.7023257312017, 173.3942539797446);
    glVertex2f(1458.719462388937, 172.8550438229197);
    glVertex2f(1516.2801721677774, 176.0416721854859);
    glVertex2f(1591.174650869118, 178.8967681402078);
    glVertex2f(1632.7243097108271, 182.4874793981337);
    glVertex2f(1776.8882842657895, 183.7848998782939);
    glVertex2f(1898.0981234791245, 186.0936587204529);
    glVertex2f(1899.7411341909453, 120.2469643223406);
    glVertex2f(1636.63514177021, 120.9240695881507);
    glVertex2f(1063.130160015958, 120.4505495726302);
    glVertex2f(1388.7023257312017, 173.3942539797446);
    glVertex2f(1458.719462388937, 172.8550438229197);
    glVertex2f(1516.2801721677774, 176.0416721854859);
    glVertex2f(1591.174650869118, 178.8967681402078);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(79/255.0f,76/255.0f,75/255.0f);//road
    glVertex2f(0, 100);
    glVertex2f(0, 0);
    glVertex2f(1900, 0);
    glVertex2f(1900, 100);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(174/255.0f,130/255.0f,94/255.0f);//footpath border
    glVertex2f(1899.7411341909453, 120);
    glVertex2f(1900, 100);
    glVertex2f(0, 100);
    glVertex2f(0, 120);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(227/255.0f,206/255.0f,181/255.0f);//footpath border
    glVertex2f(1899.7411341909453, 120);
    glVertex2f(1899.7868107556894, 112.0567560675852);
    glVertex2f(0.048643298235, 112.0567560675852);
    glVertex2f(0, 120);
    glEnd();

    glBegin(GL_POLYGON);//tree dark
    glColor3f(69/255.0f,108/255.0f,49/255.0f);
    glVertex2f(626.5531659392285, 239.9079395586687);
    glVertex2f(624.6077410164763, 198.2202626425419);
    glVertex2f(983.0939155044985, 197.9019686794848);
    glVertex2f(979.8282336149927, 236.9985081822302);
    glEnd();

    glColor3f(69/255.0f,108/255.0f,49/255.0f);//dark circle tree
    drawFilledCircle(441.9677674938565, 230.3325596017902,65,100);

    glColor3f(109/255.0f,160/255.0f,55/255.0f); // circle light green tree
    drawFilledCircle(877.1861950877204, 257.420248581478,15,100);
    glColor3f(109/255.0f,160/255.0f,55/255.0f);
    drawFilledCircle(901.5679325837542, 264.3207403256395,19,100);
    glColor3f(109/255.0f,160/255.0f,55/255.0f);
    drawFilledCircle(857.3158348263358, 254.5849095413861,8,100);
    glColor3f(109/255.0f,160/255.0f,55/255.0f);
    drawFilledCircle(860.9202765474273, 236.8742271095746,17,100);
    glColor3f(109/255.0f,160/255.0f,55/255.0f);
    drawFilledCircle(900.0445534405998, 237.5820072633387,25,100);
    glColor3f(109/255.0f,160/255.0f,55/255.0f);
    drawFilledCircle(919.0121996534267, 246.0444955736783,15,100);
    glColor3f(109/255.0f,160/255.0f,55/255.0f);
    drawFilledCircle(643.4964599730763, 280.4174835833213,27,100);
    glColor3f(109/255.0f,160/255.0f,55/255.0f);
    drawFilledCircle(600.3064091787702, 269.8316868200093,20,100);
    glColor3f(109/255.0f,160/255.0f,55/255.0f);
    drawFilledCircle(626.5531659392285, 239.9079395586687,38,100);
    glColor3f(109/255.0f,160/255.0f,55/255.0f);
    drawFilledCircle(739.699755420198, 266.1986804750285,28,100);
    glColor3f(109/255.0f,160/255.0f,55/255.0f);
    drawFilledCircle(712.4739532342994, 242.803844797437,27,100);
    glColor3f(109/255.0f,160/255.0f,55/255.0f);
    drawFilledCircle(771.7997136023084, 227.9337996969152,27,100);
    glColor3f(109/255.0f,160/255.0f,55/255.0f);
    drawFilledCircle(577.2904990189961, 244.5190199494028,24,100);//
    glColor3f(109/255.0f,160/255.0f,55/255.0f);
    drawFilledCircle(503.0751617724014, 282.76581219975,40,100);
    glColor3f(109/255.0f,160/255.0f,55/255.0f);
    drawFilledCircle(543.1322828457323, 251.929888825589,24,100);
    glColor3f(109/255.0f,160/255.0f,55/255.0f);
    drawFilledCircle(814.8396613415052, 230.5401467036407,21,100);
    glColor3f(109/255.0f,160/255.0f,55/255.0f);
    drawFilledCircle(840, 230,15,100);
    glColor3f(109/255.0f,160/255.0f,55/255.0f);
    drawFilledCircle(946.6788313534483, 238.5549727794162,17,100);
    glColor3f(109/255.0f,160/255.0f,55/255.0f);
    drawFilledCircle(975.3223370911667, 221.8866675758057,27,100);
    glColor3f(109/255.0f,160/255.0f,55/255.0f);
    drawFilledCircle(787.4539831028728, 213.3932503429557,26,100);
    glColor3f(109/255.0f,160/255.0f,55/255.0f);
    drawFilledCircle(677.1147920915023, 243.1479926458429,26,100);

    // --- Draw MOVING foreground elements ---
    glPushMatrix();
    glTranslatef(_moveCarAIUB, 0, 0);
    // The car's original vertices are high up, so we need to translate it down
    // and scale it to a reasonable size for the scene.
    // You can adjust these values to change the car's size and vertical position.
    glTranslatef(0, -50, 0); // Move car down
    glScalef(0.4, 0.4, 1.0); // Make car smaller
    carAIUB();
    glPopMatrix();

    glutSwapBuffers();

    }

}


bool isNight=false;
float _moveCloud =0.0f;
float _moveCloud2 =0.0f;
float _moveBus =0.0f;
float busSpeed =2.5f;
float _moveCar =0.0f;
float carSpeed = 3.0f;


void sky(){

if (isNight== true)
        glColor3ub(10, 15, 35);  // Dark sky
    else
        glColor3ub(154, 198, 230);  // Day sky
glBegin(GL_QUADS);
glVertex2f(0,0);
glVertex2f(1900,0);
glVertex2f(1900,1000);
glVertex2f(0,1000);
glEnd();

}
void cloudD(float x,float y,float z)
{
glPushMatrix();
glTranslatef(x,y,z);
glBegin(GL_POLYGON);

for (int i = 0; i < 200; i++) {
  /*if (isNight)
    glColor3ub(180, 180, 200);
  else*/
    glColor3ub(230, 247, 249);
   float pi = 3.1416;
   float A = (i * 2 * pi) / 200;
   float r = 36.188;
   float x = r * cos(A);
   float y = r * sin(A);

glVertex2f(x +100, y + 850);

}
glEnd();
glBegin(GL_POLYGON);

for (int i = 0; i < 200; i++) {
 //if (isNight)
//glColor3ub(180, 180, 200);

//else

    glColor3ub(230, 247, 249);
    float pi = 3.1416;
    float A = (i * 2 * pi) / 200;
    float r = 54.389;
    float x = r * cos(A);
    float y = r * sin(A);
    glVertex2f(x +175.4764697827818, y + 862.5580932744411);
}

glEnd();
glBegin(GL_POLYGON);

for (int i = 0; i < 200; i++) {
 /* if (isNight)
glColor3ub(180, 180, 200);

else*/
  glColor3ub(230, 247, 249);
  float pi = 3.1416;
  float A = (i * 2 * pi) / 200;
  float r = 37.263;
  float x = r * cos(A);
  float y = r * sin(A);
  glVertex2f(x +240.3526658669513, y + 844.4997706530764);

}
glEnd();
glPopMatrix();
}

void upTree(float x, float y, float z){
glPushMatrix();
glTranslatef(x,y,z);
glColor3ub(43, 115, 26);
glBegin(GL_POLYGON);
glVertex2f(535.72, 635.05);
glVertex2f(536.19, 642.52);
glVertex2f(534.90, 650.08);
glVertex2f(532.28, 659.27);
glVertex2f(521.62, 670.71);
glVertex2f(509.83, 674.78);
glVertex2f(498.45, 674.22);
glVertex2f(490.06, 669.92);
glVertex2f(482.66, 662.10);
glVertex2f(473.03, 655.00);
glVertex2f(475.464, 663.22);
glVertex2f(471.2248885359394, 671.50);
glVertex2f(457.2100174874061, 683.96);
glVertex2f(442.8684160703196, 690.99);
glVertex2f(426.1696183097782, 695.96);
glVertex2f(406.4154110303971, 693.60);
glVertex2f(385.5784543504582, 678.51);
glVertex2f(374.4900286596143, 660.02);
glVertex2f(367.9259098195653, 641.74);
glVertex2f(366.8919596190805, 627.12);
glVertex2f(352.5141841345921, 626.04);
glVertex2f(337.3050096277325, 623.23);
glVertex2f(324.1928155296737, 608.22);
glVertex2f(325.4656860287712, 588.49);
glVertex2f(330.841194594607, 576.03);
glVertex2f(349.6608000731215, 575.82);
glVertex2f(369.7132095470442, 575.23);
glVertex2f(384.6937525190891, 569.56);
glVertex2f(399.7078749959324, 560.81);
glVertex2f(417.8499396554514, 546.42);
glVertex2f(427.9727699141295, 541.89);
glVertex2f(436.348277248895, 536.99);
glVertex2f(433.8956370718327, 542.39);
glVertex2f(414.2874617532249, 562.15);
glVertex2f(413.4708205997054, 588.33);
glVertex2f(413.4708205997054, 611.48);
glVertex2f(412.431543140612, 635.08);
glVertex2f(439.5865627123527, 636.08);
glEnd();
glPopMatrix();
}
void building1()
{
//right most building

glColor3ub(214, 173, 109);
glBegin(GL_POLYGON);
glVertex2f(1600, 140);
glVertex2f(1630.45, 140);
glVertex2f(1630.45, 531.22);
glVertex2f(1603.88, 521.57);
glEnd();

//right most building upper part
glColor3ub(227, 184, 118);
glBegin(GL_POLYGON);
glVertex2f(1630.45, 531.22);
glVertex2f(1629.56, 510.31);
glVertex2f(1842.22, 511.09);
glVertex2f(1843.77, 530.36);
glEnd();

//right most building middle part
glColor3ub(235, 192, 127);
glBegin(GL_POLYGON);
glVertex2f(1629.56, 510.31);
glVertex2f(1842.22, 511.09);
glVertex2f(1842.58, 140.00);
glVertex2f(1629.57, 140.00);
glEnd();
}

void building1win(float x, float y, float z)
{
//window
glPushMatrix();
glTranslatef(x,y,z);
if (isNight== true)
        glColor3ub(232, 255, 0);
    else
        glColor3ub(115, 110, 104);// Day

glBegin(GL_POLYGON);
glVertex2f(1654.60, 377.41);
glVertex2f(1654.60, 348.72);
glVertex2f(1678.85, 348.72);
glVertex2f(1678.85, 377.41);
glEnd();
glPopMatrix();
}

void building2()
{
//rrright side block part 1
glColor3ub(214, 173, 109);
glBegin(GL_POLYGON);
glVertex2f(1330.74, 138.46);
glVertex2f(1330.69, 530.43);
glVertex2f(1409.96, 574.65);
glVertex2f(1409.48, 138.46);
glEnd();

// rightside line
glLineWidth(4);
glColor3ub(186, 153, 110);
glBegin(GL_LINES);
glVertex2f(1406.9667384536176, 562.04);
glVertex2f(1336.6255243640915, 521.40);

glEnd();

//right side block shade 2
glColor3ub(201, 163, 103);
glBegin(GL_POLYGON);
glVertex2f(1336.50, 140.27);
glVertex2f(1336.50, 475.89);
glVertex2f(1396.27, 515.67);
glVertex2f(1396.27, 140.27);
glEnd();

//right side block part 2
glColor3ub(235, 192, 127);
glBegin(GL_POLYGON);
glVertex2f(1410.48, 140.00);
glVertex2f(1410.48, 574.65);
glVertex2f(1603.84, 574.65);
glVertex2f(1603.84, 140.00);
glEnd();

//middle shade
glColor3ub(227, 184, 118);
glBegin(GL_POLYGON);
glVertex2f(1454.34, 140.34);
glVertex2f(1455.06, 447.61);
glVertex2f(1456.89, 465.45);
glVertex2f(1471.07, 480.09);
glVertex2f(1487.54, 484.21);
glVertex2f(1506.75, 484.67);
glVertex2f(1526.68, 478.72);
glVertex2f(1537.95, 468.66);
glVertex2f(1550, 450);
glVertex2f(1546.86, 140.70);
glEnd();

//line
glLineWidth(4);
glColor3ub(186, 153, 110);
glBegin(GL_LINES);
glVertex2f(1406.9667384536176, 562.04);
glVertex2f(1606.570466427665, 562.18);
glEnd();
}
void building4()
{
//1st Block
glColor3ub(235, 192, 127);
glBegin(GL_POLYGON);
glVertex2f(179.02, 575.23);
glVertex2f(179.02, 140.00);
glVertex2f(369.71, 140.00);
glVertex2f(369.71, 575.23);
glEnd();
//line
glLineWidth(4);
glColor3ub(186, 153, 110);
glBegin(GL_LINES);
glVertex2f(368.98, 560.00);
glVertex2f(180.00, 560.00);
glEnd();

//middle shade
glColor3ub(227, 184, 118);
glBegin(GL_POLYGON);
glVertex2f(233.80, 140.00);
glVertex2f(233.80, 453.103);
glVertex2f(238.95, 466.25);
glVertex2f(248.016, 475.06);
glVertex2f(260, 480);
glVertex2f(273.96, 484.12);
glVertex2f(287.91, 484.85);
glVertex2f(304.55, 480.94);
glVertex2f(319.24, 472.12);
glVertex2f(327.105, 454.38);
glVertex2f(327.105, 140.00);
glEnd();

//side block shade
glColor3ub(214, 173, 109);
glBegin(GL_POLYGON);
glVertex2f(369.67, 138.46);
glVertex2f(369.67, 575.23);
glVertex2f(437.65, 535.72);
glVertex2f(437.65, 138.46);
glEnd();
// rightside line
glLineWidth(4);
glColor3ub(186, 153, 110);
glBegin(GL_LINES);
glVertex2f(368.98, 560.81);
glVertex2f(437.63, 516.37);
glEnd();


//block rightside shade 2
glColor3ub(201, 163, 103);
glBegin(GL_POLYGON);
glVertex2f(384.68, 139.64);
glVertex2f(384.55, 503.21);
glVertex2f(437.29, 475.20);
glVertex2f(437.65, 139.64);
glEnd();
}


void building5()
{
/*//extra triangle
glColor3ub(230, 188, 124);
glBegin(GL_TRIANGLES);
glVertex2f(21.26, 531.11);
glVertex2f(6.5, 546.57);
glVertex2f(21.16, 545.82);
glEnd();*/

//extra triangle
glColor3ub(230, 188, 124);
glBegin(GL_TRIANGLES);
glVertex2f(21.26, 531.11);
glVertex2f(6.5, 546.57);
glVertex2f(21.16, 545.82);
glEnd();

//leftmost block
glColor3ub(230, 188, 124);
glBegin(GL_POLYGON);
glVertex2f(179.03, 140.00);
glVertex2f(179.03, 546.22);
glVertex2f(20.56, 546.38);
glVertex2f(20.88, 140.00);
glEnd();
}
void building5win(float x, float y, float z)
{
//window
glPushMatrix();
glTranslatef(x,y,z);
if (isNight== true)
        glColor3ub(232, 255, 0);
    else
        glColor3ub(115, 110, 104);// Day
glBegin(GL_POLYGON);
glVertex2f(50.82, 489.03);
glVertex2f(77.80, 489.03);
glVertex2f(77.80, 458.24);
glVertex2f(50.82, 458.24);
glEnd();
glPopMatrix();
}
void building3(){

//main building
glColor3ub(182,103,68);
glBegin(GL_POLYGON);
glVertex2f(437.65, 138.464);
glVertex2f(437.65,  536.99);
glVertex2f(1337.21, 536.99);
glVertex2f(1337.21, 138.464);
glEnd();

glColor3ub(182,103,68);
glBegin(GL_TRIANGLES);
glVertex2f(1361.33, 558.93);
glVertex2f(1332.78, 558.93);
glVertex2f(1332.69, 530.43);
glEnd();

glColor3ub(182,103,68);
glBegin(GL_TRIANGLES);
glVertex2f(415.174, 562.82);
glVertex2f(443.55,  533.76);
glVertex2f(443.55,  562.82);
glEnd();

glColor3ub(182,103,68);
glBegin(GL_POLYGON);
glVertex2f(438.85, 530.43);
glVertex2f(438.85, 636.08);
glVertex2f(1333.82,636.08);
glVertex2f(1333.69, 530.43);
glEnd();

glColor3ub(182,103,68);
glBegin(GL_POLYGON);
glVertex2f(1333.78, 559.21);
glVertex2f(1333.82, 636.08);
glVertex2f(1364.40, 636.08);
glVertex2f(1364.40, 559.21);
glEnd();

glColor3ub(182,103,68);
glBegin(GL_POLYGON);
glVertex2f(414.28, 562.15);
glVertex2f(414.43, 636.08);
glVertex2f(439.58, 636.08);
glVertex2f(439.58, 562.15);
glEnd();

//upper part
glColor3ub(182,103,68);
glBegin(GL_POLYGON);
glVertex2f(579.86, 654.49);
glVertex2f(560.51, 654.18);
glVertex2f(560.67, 668.36);
glVertex2f(604.59, 668.98);
glVertex2f(655.23, 686.51);
glVertex2f(684.45, 695.08);
glVertex2f(707.56, 700.86);
glVertex2f(736.25, 707.93);
glVertex2f(774.82, 714.17);
glVertex2f(810.66, 718.45);
glVertex2f(836.53, 722.94);
glVertex2f(858.10, 722.77);
glVertex2f(887.52, 723.34);
glVertex2f(908.18, 724.10);
glVertex2f(927.54, 723.32);

glVertex2f(948.68, 723.01);
glVertex2f(985.48, 717.99);
glVertex2f(1026.49, 711.37);
glVertex2f(1085.44, 698.659);
glVertex2f(1127.06, 687.50);
glVertex2f(1161.81, 675.490);
glVertex2f(1178.43, 669.66);
glVertex2f(1221.51, 669.52);
glVertex2f(1221.10, 656.36);
glVertex2f(1216.56, 656.61);
glVertex2f(1216.56, 636.25);
glEnd();

glColor3ub(182,103,68);
glBegin(GL_POLYGON);
glVertex2f(1209.56, 636.25);
glVertex2f(1209.56, 655.40);
glVertex2f(569.87, 655.40);
glVertex2f(569.87, 636.19);
glEnd();


glColor3ub(186, 153, 110);
glBegin(GL_POLYGON);
glVertex2f(414.28, 562.93);
glVertex2f(1361.33,562.93);
glVertex2f(1328.69,520.43);
glVertex2f(454.59, 520.19);
glEnd();

//left 1st pillar lower part shade
glColor3ub(176, 146, 99);
glBegin(GL_POLYGON);
glVertex2f(486.08, 218.28);
glVertex2f(486.08, 200.42);
glVertex2f(501.30, 200.42);
glVertex2f(501.30, 218.28);
glEnd();

//left 1st pillar lower part
glColor3ub(214, 173, 109);
glBegin(GL_POLYGON);
glVertex2f(435.42, 218.28);
glVertex2f(486.08, 218.28);
glVertex2f(486.08, 200.04);
glVertex2f(435.42, 200.04);
glEnd();


//left 1st pillar
glColor3ub(182,103,68);
glBegin(GL_POLYGON);
glVertex2f(480, 540);
glVertex2f(440, 540);
glVertex2f(441.21, 220.15);
glVertex2f(481.53, 220.15);
glEnd();

//side part of pillar left 1st
glColor3ub(170,92,61);
glBegin(GL_POLYGON);
glVertex2f(496.64, 220.26);
glVertex2f(481.53, 220.15);
glVertex2f(481.00, 540.00);
glVertex2f(496.98, 526.99);
glEnd();

//left 1st pillar upper shade
glColor3ub(186, 153, 110);
glBegin(GL_POLYGON);
glVertex2f(433.41, 540.39);
glVertex2f(433.41, 556.75);
glVertex2f(486.00, 556.90);
glVertex2f(486.00, 540.27);
glEnd();

glColor3ub(186, 153, 110);
glBegin(GL_POLYGON);
glVertex2f(484.36, 540.27);
glVertex2f(486.00, 555.90);
glVertex2f(508.31, 520.81);
glVertex2f(497.49, 520.12);
glVertex2f(497.43, 530.24);
glVertex2f(480, 540);
glEnd();

glColor3ub(186, 153, 110);
glBegin(GL_TRIANGLES);
glVertex2f(497.43, 530.24);
glVertex2f(508.31, 520.81);
glVertex2f(497.49, 520.121);
glEnd();

//left 1st pillar side block
glColor3ub(172,94,63);
glBegin(GL_POLYGON);
glVertex2f(497.12, 199.63);
glVertex2f(497.49, 520.12);
glVertex2f(536.96, 519.17);
glVertex2f(537.94, 201.32);
glEnd();



//building glass
glColor3ub(70,101,116);
glBegin(GL_POLYGON);
glVertex2f(526.41, 201.35);
glVertex2f(526.44, 521.81);
glVertex2f(1237.62, 521.52);
glVertex2f(1237.60, 201.36);
glEnd();
//middle part detailing

glLineWidth(1);
glColor3ub(56,52,51);
glBegin(GL_LINES);
glVertex2f(853.29, 521.97);
glVertex2f(853.29, 200.48);
glEnd();

glLineWidth(1);
glColor3ub(56,52,51);
glBegin(GL_LINES);
glVertex2f(924.71, 522.73);
glVertex2f(924.71, 201.30);
glEnd();


glLineWidth(1);
glColor3ub(56,52,51);
glBegin(GL_LINES);
glVertex2f(816.72, 521.60);
glVertex2f(816.72, 202.17);
glEnd();

glLineWidth(1);
glColor3ub(56,52,51);
glBegin(GL_LINES);
glVertex2f(583.38, 522.37);
glVertex2f(583.38, 201.52);
glEnd();

glLineWidth(1);
glColor3ub(56,52,51);
glBegin(GL_LINES);
glVertex2f(1192.30, 520.05);
glVertex2f(1192.30, 200.42);
glEnd();

glLineWidth(1);
glColor3ub(56,52,51);
glBegin(GL_LINES);
glVertex2f(1155.55, 520.85);
glVertex2f(1155.55, 200.52);
glEnd();

glLineWidth(1);
glColor3ub(56,52,51);
glBegin(GL_LINES);
glVertex2f(1122.18, 426.38);
glVertex2f(1231.40, 426.38);
glEnd();

glLineWidth(1);
glColor3ub(56,52,51);
glBegin(GL_LINES);
glVertex2f(1123.54, 336.83);
glVertex2f(1231.40, 336.83);
glEnd();

glLineWidth(1);
glColor3ub(56,52,51);
glBegin(GL_LINES);
glVertex2f(1122.86, 375.50);
glVertex2f(1231.40, 375.50);
glEnd();

glLineWidth(1);
glColor3ub(56,52,51);
glBegin(GL_LINES);
glVertex2f(1123.10, 276.28);
glVertex2f(1232.10, 276.28);
glEnd();

glLineWidth(1);
glColor3ub(56,52,51);
glBegin(GL_LINES);
glVertex2f(543.53, 424.84);
glVertex2f(614.54, 424.84);
glEnd();

glLineWidth(1);
glColor3ub(56,52,51);
glBegin(GL_LINES);
glVertex2f(543.91, 373.41);
glVertex2f(614.54, 373.41);
glEnd();

glLineWidth(1);
glColor3ub(56,52,51);
glBegin(GL_LINES);
glVertex2f(543.91,337.46);
glVertex2f(614.54,337.46);
glEnd();

glLineWidth(1);
glColor3ub(56,52,51);
glBegin(GL_LINES);
glVertex2f(543.91, 273.41);
glVertex2f(614.54, 273.41);
glEnd();

glLineWidth(1);
glColor3ub(56,52,51);
glBegin(GL_LINES);
glVertex2f(779.46, 426.02);
glVertex2f(963.87, 426.02);
glEnd();

glLineWidth(1);
glColor3ub(56,52,51);
glBegin(GL_LINES);
glVertex2f(780, 280);
glVertex2f(963.56,280);
glEnd();

glLineWidth(1);
glColor3ub(56,52,51);
glBegin(GL_LINES);
glVertex2f(889.945,279.79);
glVertex2f(889.94,199.31);
glEnd();


glColor3ub(56,52,51);
glBegin(GL_POLYGON);
glVertex2f(1236.96, 522.25);
glVertex2f(1236.96, 200.26);
glVertex2f(1227.83, 200.26);
glVertex2f(1227.83, 522.25);
glEnd();


glColor3ub(56,52,51);
glBegin(GL_POLYGON);
glVertex2f(526.44, 200.19);
glVertex2f(526.44, 522.81);
glVertex2f(545.82, 522.81);
glVertex2f(545.82, 200.19);
glEnd();
//black line
glColor3ub(56,52,51);
glBegin(GL_POLYGON);
glVertex2f(686.14, 522.32);
glVertex2f(686.14, 214.84);
glVertex2f(674.04, 214.84);
glVertex2f(674.04, 201.00);
glVertex2f(666.18, 201.00);
glVertex2f(666.18, 522.32);

glEnd();

glColor3ub(113,67,48);
glBegin(GL_POLYGON);
glVertex2f(666.32, 522.32);
glVertex2f(666.32, 201.00);
glVertex2f(613.52, 201.00);
glVertex2f(613.52, 522.32);
glEnd();



// 2nd left pillar
glColor3ub(182,103,68);
glBegin(GL_POLYGON);
glVertex2f(684.65, 214.18);
glVertex2f(684.80, 535.51);
glVertex2f(722.57, 535.03);
glVertex2f(722.54, 214.18);
glEnd();


// side part of 2nd left pillar
glColor3ub(170,92,61);
glBegin(GL_POLYGON);
glVertex2f(722.54, 214.18);
glVertex2f(722.54, 535.94);
glVertex2f(736.76, 516.94);
glVertex2f(736.76, 214.18);
glEnd();

glColor3ub(170,92,61);
glBegin(GL_POLYGON);
glVertex2f(722.54, 214.18);
glVertex2f(722.54, 535.94);
glVertex2f(736.76, 516.94);
glVertex2f(736.76, 214.18);
glEnd();


//2nd pillar lower part
glColor3ub(214, 173, 109);
glBegin(GL_POLYGON);
glVertex2f(676.60, 215.16);
glVertex2f(676.60, 200.78);
glVertex2f(725.68, 200.78);
glVertex2f(725.68, 215.16);
glEnd();

//2nd pillar lower part shade

glColor3ub(186, 153, 110);
glBegin(GL_POLYGON);
glVertex2f(738.45, 215.16);
glVertex2f(725.68, 215.16);
glVertex2f(725.68, 200.78);
glVertex2f(738.45, 200.78);
glEnd();

//Line
glColor3ub(56,52,51);
glBegin(GL_POLYGON);
glVertex2f(744.33, 199.72);
glVertex2f(738.62, 199.72);
glVertex2f(738.62, 217.79);
glVertex2f(733.14, 217.79);
glVertex2f(733.14, 519.99);
glVertex2f(739.20, 521.84);
glVertex2f(744.33, 521.84);
glEnd();

glColor3ub(113,67,48);
glBegin(GL_POLYGON);
glVertex2f(744.33, 200.33);
glVertex2f(744.33, 521.84);
glVertex2f(778.50, 521.84);
glVertex2f(778.50, 200.33);
glEnd();

// 3rd left pillar
glColor3ub(182,103,68);
glBegin(GL_POLYGON);
glVertex2f(1019.60, 534.31);
glVertex2f(1056.40, 534.51);
glVertex2f(1056.62, 216.02);
glVertex2f(1019.99, 216.02);
glEnd();

//3rd left pillar upper shade
glColor3ub(170,92,61);
glBegin(GL_POLYGON);
glVertex2f(1019.60, 534.31);
glVertex2f(1005.11, 521.43);
glVertex2f(1005.11, 216.02);
glVertex2f(1019.99, 216.02);
glEnd();

//4th left pillar
glColor3ub(182,103,68);
glBegin(GL_POLYGON);
glVertex2f(1295.03, 536.44);
glVertex2f(1295.13, 218.02);
glVertex2f(1337.15, 218.02);
glVertex2f(1337.75, 536.01);
glEnd();
//4th left pillar shade
glColor3ub(170,92,61);
glBegin(GL_POLYGON);
glVertex2f(1293.87, 534.47);
glVertex2f(1279.00, 534.47);
glVertex2f(1279.00, 218.65);
glVertex2f(1293.87, 218.65);
glEnd();

//left 4th pillar side block
glColor3ub(172,94,63);
glBegin(GL_POLYGON);
glVertex2f(1237.80, 525.15);
glVertex2f(1237.80, 200.97);
glVertex2f(1279.38, 200.97);
glVertex2f(1279.38, 525.15);
glEnd();
//line
glColor3ub(56,52,51);
glBegin(GL_POLYGON);
glVertex2f(1005.11, 221.22);
glVertex2f(1001.49, 218.44);
glVertex2f(1001.80, 200.33);
glVertex2f(993.10, 200.70);
glVertex2f(993.10, 521.43);
glVertex2f(1005.11, 521.43);
glEnd();

glColor3ub(113,67,48);
glBegin(GL_POLYGON);
glVertex2f(995.10, 201.44);
glVertex2f(995.10, 521.33);
glVertex2f(963.24, 521.33);
glVertex2f(963.24, 201.44);
glEnd();


//middle part of the building
glColor3ub(56,52,51);
glBegin(GL_POLYGON);
glVertex2f(743.64, 378.08);
glVertex2f(760, 380);
glVertex2f(776.01, 381.68);
glVertex2f(794.74, 383.84);
glVertex2f(812.75, 384.56);
glVertex2f(826.078, 384.56);
glVertex2f(848.76, 384.56);
glVertex2f(872.89, 384.56);
glVertex2f(894.14, 383.84);
glVertex2f(915.39, 383.48);
glVertex2f(944.98, 383.84);
glVertex2f(960.85, 382.32);
glVertex2f(985.13, 380.80);
glVertex2f(1000, 380);
glVertex2f(1003.62, 336.57);
glVertex2f(985.59, 341.56);
glVertex2f(967.55, 341.56);
glVertex2f(942.61, 343.55);
glVertex2f(915.09, 343.55);
glVertex2f(888.80, 343.55);
glVertex2f(830.43, 342.96);
glVertex2f(805.54, 342.96);
glVertex2f(784.82, 341.57);
glVertex2f(765.28, 339.90);
glVertex2f(736.96, 335.65);
glEnd();

//middleeee part under shade
glColor3ub(78,81,82);
glBegin(GL_POLYGON);
glVertex2f(812.76, 384.59);
glVertex2f(812.76, 344.47);
glVertex2f(888.33, 344.47);
glVertex2f(888.33, 384.59);
glEnd();

glColor3ub(68,70,72);
glBegin(GL_POLYGON);
glVertex2f(888.33, 384.59);
glVertex2f(888.33, 344.71);
glVertex2f(944.64, 344.71);
glVertex2f(944.64, 384.59);
glEnd();

glColor3ub(67,68,70);
glBegin(GL_POLYGON);
glVertex2f(812.75, 384.56);
glVertex2f(811.76, 342.21);
glVertex2f(779.38, 341.73);
glVertex2f(779.43, 382.54);
glEnd();

glColor3ub(58,60,63);
glBegin(GL_POLYGON);
glVertex2f(943.92, 383.84);
glVertex2f(943.92, 342.71);
glVertex2f(968.55, 342.71);
glVertex2f(968.55, 383.84);
glEnd();



//line 3rd pillar left side
glColor3ub(56,52,51);
glBegin(GL_POLYGON);

glVertex2f(1059.89, 200.28 );
glVertex2f(1059.89, 218.34 );
glVertex2f(1055.36, 218.39 );
glVertex2f(1055.36, 522.12);
glVertex2f(1071.94, 522.43 );
glVertex2f(1071.94, 200.28);
glEnd();
//block
glColor3ub(113,67,48);
glBegin(GL_POLYGON);
glVertex2f(1122.50, 200.49);
glVertex2f(1122.50, 522.43);
glVertex2f(1070.94, 522.43);
glVertex2f(1070.94, 200.49);
glEnd();

}
rightmostPillar(float x,float y,float z){
glPushMatrix();
glTranslatef(x,y,z);
glColor3ub(214, 173, 109);
glBegin(GL_POLYGON);
glVertex2f(1013.81, 215.78);
glVertex2f(1062.36, 215.78);
glVertex2f(1062.68, 200.78);
glVertex2f(1013.81, 200.78);
glEnd();

// 3nd left pillar lower part shade
glColor3ub(186, 153, 110);
glBegin(GL_POLYGON);
glVertex2f(1013.81, 215.78);
glVertex2f(1001.49, 215.78);
glVertex2f(1001.49, 200.78);
glVertex2f(1013.81, 200.78);
glEnd();
glPopMatrix();
}

void shiri()
{
glColor3ub(182,103,68);
glBegin(GL_LINES);
glVertex2f(431.6659453494586, 198.30);
glVertex2f(1341.8679560434157, 200.17);
glEnd();

glColor3ub(186, 153, 110);
glBegin(GL_LINES);
glVertex2f(440.0280599810559, 192.02);
glVertex2f(1332.048504913962, 192.53);
glEnd();

glColor3ub(182,103,68);
glBegin(GL_LINES);
glVertex2f(432.8631692415373, 185.18);
glVertex2f(1342.9590061689128, 185.25);
glEnd();

glColor3ub(186, 153, 110);
glBegin(GL_LINES);
glVertex2f(440, 180);
glVertex2f(1333.1395550394573, 177.25);
glEnd();
}

void bus(){
//bus
glColor3ub(235, 201, 61);
glBegin(GL_POLYGON);
glVertex2f(1109.01, 273.57);
glVertex2f(1096.65, 270.75);
glVertex2f(1085.72, 265.83);
glVertex2f(1077.52, 256.53);
glVertex2f(1072.05, 246.69);
glVertex2f(1068.02, 236.29);
glVertex2f(1061.74, 217.09);
glVertex2f(1058.04, 203.05);
glVertex2f(1051.76, 181.63);
glVertex2f(1049.19, 164.59);
glVertex2f(1047.43, 149.49);
glVertex2f(1047.43, 133.93);
glVertex2f(1048.71, 109.08);
glVertex2f(1056.05, 103.94);
glVertex2f(1067.59, 101.53);
glVertex2f(1082.85, 98.94);
glVertex2f(1094.03, 98.16);
glVertex2f(1102.92, 96.65);
glVertex2f(1258.69, 97.22);
glVertex2f(1543.24, 96.61);
glVertex2f(1632.50, 96.61);
glVertex2f(1646.78, 104.35);
glVertex2f(1647.98, 112.69);
glVertex2f(1647.98, 250.67);
glVertex2f(1639.10, 264.38);
glVertex2f(1627.65, 271.48);
glVertex2f(1612.66, 273.57);
glVertex2f(1589.10, 273.57);
glEnd();

//window leftmost
glColor3ub(50, 84, 120);
glBegin(GL_POLYGON);
glVertex2f(1072.05, 246.69);
glVertex2f(1068.02, 236.29);
glVertex2f(1061.74, 217.09);
glVertex2f(1058.04, 203.05);
glVertex2f(1051.76, 181.63);
glVertex2f(1090.78, 181.63);
glVertex2f(1100.42, 225.58);
glVertex2f(1105.20, 247.48);
glEnd();

//window1
glColor3ub(50, 84, 120);
glBegin(GL_POLYGON);
glVertex2f(1122.19, 246.63);
glVertex2f(1110.77, 190.83);
glVertex2f(1111.23, 183.18);
glVertex2f(1117.13, 180.34);
glVertex2f(1160.28, 180.34);
glVertex2f(1160.46, 246.41);
glEnd();

//window2
glColor3ub(50, 84, 120);
glBegin(GL_POLYGON);
glVertex2f(1185.30, 250.18);
glVertex2f(1185.30, 192.42);
glVertex2f(1624.29, 192.42);
glVertex2f(1624.29, 250.18);
glEnd();
}
buswheel(float x, float y, float z){
glPushMatrix();
glTranslatef(x,y,z);
glBegin(GL_POLYGON);
for (int i = 0; i < 200; i++) {
  /*if (isNight)
    glColor3ub(180, 180, 200);
  else*/
    glColor3ub(79,79,79);
   float pi = 3.1416;
   float A = (i * 2 * pi) / 200;
   float r = 33.90;
   float x = r * cos(A);
   float y = r * sin(A);

glVertex2f(x +1210.92, y + 102.56);
}
glEnd();

glBegin(GL_POLYGON);
for (int i = 0; i < 200; i++) {
  /*if (isNight)
    glColor3ub(180, 180, 200);
  else*/
    glColor3ub(162,168,168);
   float pi = 3.1416;
   float A = (i * 2 * pi) / 200;
   float r = 22.43;
   float x = r * cos(A);
   float y = r * sin(A);

glVertex2f(x +1210.92, y + 102.56);
}
glEnd();
glPopMatrix();
}


void car(){
glColor3ub(224, 25, 25);
glBegin(GL_POLYGON);
glVertex2f(432.26, 183.32);
glVertex2f(420, 180);
glVertex2f(410.91, 174.45);
glVertex2f(400.11, 166.68);
glVertex2f(383.26, 154.63);
glVertex2f(368.22, 145.67);
glVertex2f(357.12, 138.00);
glVertex2f(370.42, 139.64);
glVertex2f(331.10, 138.42);
glVertex2f(312.76, 136.86);
glVertex2f(291.96, 134.84);
glVertex2f(274.96, 131.94);
glVertex2f(259.31, 126.12);
glVertex2f(249.24, 119.86);
glVertex2f(241.42, 111.34);
glVertex2f(238.05, 103.83);
glVertex2f(237.52, 92.48);
glVertex2f(237.52, 79.85);
glVertex2f(241.26, 75.37);
glVertex2f(249.09, 74.29);
glVertex2f(272.98, 74.10);
glVertex2f(538.66, 74.31);
glVertex2f(615.51, 79.20);
glVertex2f(637.80, 82.00);
glVertex2f(655.60, 84.34);
glVertex2f(660.48, 94.10);
glVertex2f(658.94, 107.21);
glVertex2f(654.53, 117.79);
glVertex2f(646.75, 118.96);
glVertex2f(640.95, 123.92);
glVertex2f(641.21, 132.65);
glVertex2f(652.26, 131.88);
glVertex2f(651.75, 144.22);
glVertex2f(634.56, 147.73);
glVertex2f(616.54, 148.59);
glVertex2f(598.25, 158.12);
glVertex2f(584.49, 165.00);
glVertex2f(563.86, 175.32);
glVertex2f(539.11, 183.00);
glVertex2f(432.26, 183.32);
glVertex2f(291.96, 134.84);
glEnd();
//window
glColor3ub(50, 84, 120);
glBegin(GL_POLYGON);
glVertex2f(451.26, 171.82);
glVertex2f(432.82, 169.91);
glVertex2f(419.47, 164.19);
glVertex2f(406.13, 156.24);
glVertex2f(393.41, 147.98);
glVertex2f(383.24, 138.85);
glVertex2f(410.70, 138.85);
glVertex2f(441.83, 138.85);
glVertex2f(520.31, 138.85);
glVertex2f(556.27, 139.17);
glVertex2f(556.39, 151.75);
glVertex2f(537.07, 170.86);
glVertex2f(527.54, 173.09);
glVertex2f(450.57, 173.09);
glEnd();
}
carwheel(float x, float y, float z){
glPushMatrix();
glTranslatef(x,y,z);

glBegin(GL_POLYGON);
for (int i = 0; i < 200; i++) {
  /*if (isNight)
    glColor3ub(180, 180, 200);
  else*/
    glColor3ub(79,79,79);
   float pi = 3.1416;
   float A = (i * 2 * pi) / 200;
   float r = 29.61;
   float x = r * cos(A);
   float y = r * sin(A);

glVertex2f(x +338.27, y + 72.05);
}
glEnd();

glBegin(GL_POLYGON);
for (int i = 0; i < 200; i++) {
  /*if (isNight)
    glColor3ub(180, 180, 200);
  else*/
    glColor3ub(162,168,168);
   float pi = 3.1416;
   float A = (i * 2 * pi) / 200;
   float r = 19.10;
   float x = r * cos(A);
   float y = r * sin(A);

glVertex2f(x +338.27, y + 72.05);

}
glEnd();

//line

glPopMatrix();
}

void road(){
//road upper part grass
glColor3ub(47, 135, 14);
glBegin(GL_POLYGON);
glVertex2f(0,150);
glVertex2f(0,120);
glVertex2f(1900,111.85);
glVertex2f(1900,150);
glEnd();

//road upper part
glColor3ub(255, 207, 140);
glBegin(GL_POLYGON);
glVertex2f(0, 120);
glVertex2f(0, 111.85);
glVertex2f(1900, 111.85);
glVertex2f(1900, 120);
glEnd();

//road upper shade
glColor3ub(186, 153, 110);
glBegin(GL_POLYGON);
glVertex2f(0, 100);
glVertex2f(0, 111.85);
glVertex2f(1900, 111.85);
glVertex2f(1900, 100);
glEnd();


//road
glColor3ub(69, 64, 64);
glBegin(GL_POLYGON);
glVertex2f(0, 100);
glVertex2f(0, 0);
glVertex2f(1900, 0);
glVertex2f(1900, 100);
glEnd();

//road line
glColor3ub(248,248,248);
glBegin(GL_POLYGON);
glVertex2f(0.22,55.14);
glVertex2f(146.21,55.14);
glVertex2f(135.01,48.16);
glVertex2f(0.22, 48.16);
glEnd();

glColor3ub(248,248,248);
glBegin(GL_POLYGON);
glVertex2f(942.34699653178, 54.20);
glVertex2f(1085.4620600535486, 54.22);
glVertex2f(1081.7651667956125, 48.30);
glVertex2f(942.34699653178, 48.30);
glEnd();

glColor3ub(248,248,248);
glBegin(GL_POLYGON);
glVertex2f(391.53, 54.20);
glVertex2f(532.31, 54.20);
glVertex2f(527.27, 48.30);
glVertex2f(383.47,48.30);
glEnd();
}
roadLine(float x,float y,float z){
glPushMatrix();
glTranslatef(x,y,z);
glBegin(GL_POLYGON);
glColor3ub(248,248,248);
glBegin(GL_POLYGON);
glVertex2f(698.37, 55.79);
glVertex2f(835.13, 55.79);
glVertex2f(830.21, 48.18);
glVertex2f(692.77, 48.18);
glEnd();
glPopMatrix();
}


void tree(float x, float y, float z)
{
     glPushMatrix();

    glTranslatef(x,y,z);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 200; i++) {
        glColor3ub(43, 115, 26);
        float pi = 3.1416;
        float A = (i * 2 * pi) / 200;
        float r = 51.76;
        float x = r * cos(A);
        float y = r * sin(A);
        glVertex2f(x +1013.072, y + 521.71);
    }
    glEnd();

     glBegin(GL_POLYGON);
    for (int i = 0; i < 200; i++) {
        glColor3ub(43, 115, 26);
        float pi = 3.1416;
        float A = (i * 2 * pi) / 200;
        float r = 50;
        float x = r * cos(A);
        float y = r * sin(A);
        glVertex2f(x +1000, y + 500);
    }
    glEnd();

    glBegin(GL_POLYGON);
    for (int i = 0; i < 200; i++) {
        glColor3ub(43, 115, 26);
        float pi = 3.1416;
        float A = (i * 2 * pi) / 200;
        float r = 51.57;
        float x = r * cos(A);
        float y = r * sin(A);
        glVertex2f(x +1022.02, y + 500.66);
    }
    glEnd();

    glLineWidth(8);
    glColor3ub(175, 104, 51);
    glBegin(GL_LINES);
    glVertex2f(1013.0721341476412, 521.7085121818801);
    glVertex2f(1012.6188084131871, 409.6149795440739);
    glEnd();

    glColor3ub(175, 104, 51);
    glBegin(GL_LINES);
    glVertex2f(985.1792483347281, 491.7105029113909);
    glVertex2f(1007.2830446393008, 474.8695152507654);
    glEnd();

     glColor3ub(175, 104, 51);
    glBegin(GL_LINES);
    glVertex2f(1018.8612236559818, 474.8695152507654);
    glVertex2f(1043.0701434181328, 491.7105029113909);
    glEnd();


    glPopMatrix();
}






//........................................................................................

void updateBus(int value) {
    _moveBus -= busSpeed;
    if (_moveBus < -1800.0f) {
        _moveBus = 1800.0f;
    }

    if (_moveBus > 1800.0f) {
        _moveBus = -1800.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(20, updateBus, 0);
}


void updateCar(int value) {
    _moveCar -= carSpeed;
    if (_moveCar < -1800.0f) {
        _moveCar = 1800.0f;
    }

    if (_moveCar> 1800.0f) {
        _moveCar = -1800.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(20, updateCar, 0);
}

void updateCloud(int value) {
    _moveCloud -= 1.5;
    if (_moveCloud < -1800.0f) {
        _moveCloud = 1800.0f;
    }

    if (_moveCloud > 1800.0f) {
        _moveCloud = -1800.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(20, updateCloud, 0);
}

void updateCloud2(int value) {
    _moveCloud2 -= 0.5;
    if (_moveCloud2 < -1800.0f) {
        _moveCloud2 = 1800.0f;
    }

    if (_moveCloud2 > 1800.0f) {
        _moveCloud2 = -1800.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(20, updateCloud2, 0);
}



void renderBitmapString(float x, float y, float z, void *font, char *string)
{
    char *c;
    glRasterPos3f(x, y,z);
    for (c=string; *c != '\0'; c++)
    {
        glutBitmapCharacter(font, *c);
    }
}

/*void sound()
{

    //PlaySound("a.wav", NULL, SND_ASYNC|SND_FILENAME);
    PlaySound("712525_mslv_bus-stop-10.wav", NULL,SND_ASYNC|SND_FILENAME|SND_LOOP);

}
*/
//key and mouse effects...........................................................................................

void handleMouse(int button, int state, int x, int y) {


    if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
            busSpeed -=1.5;
    }
    else if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
            busSpeed +=1.5;
    }
    glutPostRedisplay();
}


void handleKeypressNSU(unsigned char key, int x, int y)
{
    //day night keys
    if (key == 'n' || key == 'N') {
        isNight = true;
    } else if (key == 'B' || key == 'b') {
        isNight = false;
    }

    //carSpeed key
    if (key == 'a' || key == 'A') {
        carSpeed += 1.5;
    }
    else if (key == 'd' || key == 'D') {
        carSpeed -= 1.5;
    }

    else if (key == '3') sceneAIUB = true; // Show scene objects
    else if (key == '4') sceneAIUB = false;


}



void display() {

    glClearColor(0.9f, 0.9f, 0.9f, 1.0f);

    glClear(GL_COLOR_BUFFER_BIT);

    glLoadIdentity();
    sky();
   //move cloud
    glPushMatrix();
    glTranslatef(_moveCloud,0,0);
    cloudD(0,0,0);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(_moveCloud2,0,0);
    cloudD(1093,-60,0);
    glPopMatrix();

    tree(0,0,0);
    upTree(0,0,0);
    upTree(785.87,0,0);
    building1();
    building1win(0,0,0);
    building1win(45.52,0,0);
    building1win(91,0,0);
    building1win(136.5,0,0);
    building1win(0,55.92,0);
    building1win(45.52,55.92,0);
    building1win(91,55.92,0);
    building1win(136.5,55.92,0);
    building1win(0,110.33,0);
    building1win(45.52,110.33,0);
    building1win(91,110.33,0);
    building1win(136.5,110.33,0);
    building1win(0,-52.92,0);
    building1win(45.52,-52.92,0);
    building1win(91,-52.92,0);
    building1win(136,-52.92,0);
    building1win(0,-110.33,0);
    building1win(45.52,-110.33,0);
    building1win(91,-110.33,0);
    building1win(136,-110.33,0);
    building2();
    building3();
    rightmostPillar(0,0,0);
    rightmostPillar(280.41,0,0);
    shiri();
    building4();
    building5();
    building5win(0,0,0);
    building5win(43.72,0,0);
    building5win(87.44,0,0);
    building5win(0,-61.83,0);
    building5win(43.72,-61.83,0);
    building5win(87.44,-61.83,0);
    building5win(0,-123.66,0);
    building5win(43.72,-123.66,0);
    building5win(87.44,-123.66,0);
    building5win(0,-247.32,0);
    building5win(0,-183.49,0);
    building5win(43.72,-183.49,0);
    building5win(87.44,-183.49,0);
    building5win(0,-247.32,0);
    building5win(43.72,-247.32,0);
    building5win(87.44,-247.32,0);

    glColor3ub(255,255,255);
    renderBitmapString(486.66, 590.98, 0, GLUT_BITMAP_HELVETICA_18, "  N  O  R  T  H        S  O  U  T  H        U  N  I  V  E  R  S  I  T  Y"   );

    road();


    tree(-970,-275,0);
    tree(-770,-275,0);
    glPushMatrix();
    glScalef(0.5f, 0.5f, 1.0f);
    tree(-770,-155,0);
    glPopMatrix();

    glPushMatrix();
    glScalef(1.5f, 2.0f, 1.0f);
    tree(100,-350,0);
    glPopMatrix();


 //move car,bus
    glPushMatrix();
    glTranslatef(_moveBus,0,0);
    bus();
    buswheel(0,0,0);
    buswheel(289.30,0,0);
    glPopMatrix();


    glPushMatrix();
    glTranslatef(_moveCar,0,0);
    car();
    carwheel(0,0,0);
    carwheel(267.29,0,0);
    glPopMatrix();


    roadLine(0,0,0);
    roadLine(284.31,0,0);


    glutSwapBuffers();
    glFlush();
}

void currentScene(){
    if (sceneAIUB==true) {
        // You are on the AIUB channel
        displayAIUB();
        //keyActiveAIUB=true;
    } else {
        // You are on the NSU channel
        display();
        //keyActiveAIUB=false;

    }
}

void keyPress(unsigned char key, int x, int y){

    if(sceneAIUB==true)handleKeypressAIUB(key,x,y);
    else handleKeypressNSU(key,x,y);


}






int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitWindowSize(1900, 1000);
    glutInitWindowPosition(50, 50);
    // Use GLUT_DOUBLE for flicker-free animation
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutCreateWindow("AIUB Campus Animation");

    // Set projection to match window size
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, 1900, 0, 1000, -1, 1);
    glMatrixMode(GL_MODELVIEW);

    glutDisplayFunc(currentScene);
    glutKeyboardFunc(keyPress);
    //if(keyActiveAIUB==true)glutKeyboardFunc(handleKeypressAIUB);
    //else glutKeyboardFunc(handleKeypressNSU);

    // Start the animation timers
    glutTimerFunc(20, updateCloudAIUB, 0);
    glutTimerFunc(20, updateCloud2AIUB, 0);
    glutTimerFunc(16, updateCarAIUB, 0);

    //glutDisplayFunc(display);
    glutTimerFunc(20, updateBus, 0);
    glutTimerFunc(20, updateCar, 0);
    glutTimerFunc(20,updateCloud,0);
    glutTimerFunc(20,updateCloud2,0);
    //glutKeyboardFunc(handleKeypress);
    glutMouseFunc(handleMouse);



    //sound();

    glutMainLoop();
    return 0;
}

/*
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    //glutInitWindowSize(1366, 768);
    glutInitWindowSize(1900, 1000);
    glutInitWindowPosition(50, 50);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutCreateWindow("C++ OpenGL Scene Switcher (Press Enter)");

    // Set projection. This can be shared by both scenes.
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 1900, 0, 1000);
    glMatrixMode(GL_MODELVIEW);
/*
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, 1900, 0, 1000, -1, 1);
    glMatrixMode(GL_MODELVIEW);
*/
    // Register the main "dispatcher" callback functions(AIUB)
//    glutDisplayFunc(drawSceneAIUB);
//glutKeyboardFunc(handleKeypressAIUB);

/*
    // Register the main "dispatcher" callback functions(NSU)
    glutDisplayFunc(display);
    glutKeyboardFunc(handleKeypress);
    glutMouseFunc(handleMouse);

*/

    //glutMouseFunc(handleMouse);

    // --- Start ALL animation timers for BOTH scenes ---

    // AIUB Timers
//  glutTimerFunc(20, updateCloudAIUB, 0);
//  glutTimerFunc(20, updateCloud2AIUB, 0);
//  glutTimerFunc(16, updateCarAIUB, 0);
/*
    glutDisplayFunc(display);
    glutKeyboardFunc(handleKeypress);
    glutMouseFunc(handleMouse);


    // NSU Timers
    glutTimerFunc(20, updateBus, 0);
    glutTimerFunc(20, updateCar, 0);
    glutTimerFunc(20, updateCloud, 0);
    glutTimerFunc(20, updateCloud2, 0);

    // Start the sound for the NSU scene
    //soundNSU();
*/
/*    glutMainLoop();
    return 0;
}
*/
