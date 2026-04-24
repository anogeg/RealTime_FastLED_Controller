//inputs
let i_colors = document.querySelectorAll('input[type="color"]');
let i_hue = document.querySelectorAll('input[name="hue"]');
let i_spread = document.querySelectorAll('input[name="spread"]');
let i_blend = document.getElementById('blend');
let i_randomColor = document.querySelectorAll('input[name="randomColor"]');
let i_rgb = document.querySelectorAll('input[name="rgb"]');
let i_saturation = document.getElementById('saturation');
let i_speed = document.getElementById('speed');
let i_spawnOdd = document.getElementById('spawnOdd');
let i_minLength = document.getElementById('minLength');
let i_maxLength = document.getElementById('maxLength');
let time = Date.now();

//span
let s_spawnOdd = document.getElementById('spawnOdd_value');
let s_minLength = document.getElementById('minLength_value');
let s_maxLength = document.getElementById('maxLength_value');
let s_saturation = document.getElementById('saturation_value');
let s_speed = document.getElementById('speed_value');
let s_blend = document.getElementById('blend_value');

//affect value to inputs and span
i_colors[0].value = v_color;
i_colors[1].value = v_lowHue;
i_colors[2].value = v_highHue;

if (v_hueRange == 1)
    i_hue[0].checked = true;
else
    i_hue[1].checked = true;


if (v_spread == 1)
    i_spread[0].checked = true;
else
    i_spread[1].checked = true;


if (v_randomColor == 1)
    i_randomColor[0].checked = true;
else
    i_randomColor[1].checked = true;


if (v_rgb == 1)
    i_rgb[0].checked = true;
else
    i_rgb[1].checked = true;


i_saturation.value = v_saturation;
s_saturation.innerHTML = v_saturation;

i_speed.value = v_speed;
s_speed.innerHTML = v_speed;

i_blend.value = v_blend;
s_blend.innerHTML = v_blend;

i_spawnOdd.value = v_spawnOdd;
s_spawnOdd.innerHTML = v_spawnOdd;

i_minLength.value = v_minLength;
s_minLength.innerHTML = v_minLength;

i_maxLength.value = v_maxLength;
s_maxLength.innerHTML = v_maxLength;


//add event listener to all inputs and store button
setEvent();

//send data
function update(store) {
    if (Date.now() - time >= 100) {
        time = Date.now();
        let spread;
        let rgb;
        let randomColor;
        let hueRange;

        if (i_hue[0].checked) hueRange = 1;
        else hueRange = 0;

        if (i_spread[0].checked) spread = 1;
        else spread = 0;

        if (i_randomColor[0].checked) randomColor = 1;
        else randomColor = 0;

        if (i_rgb[0].checked) rgb = 1;
        else rgb = 0;


        const json = {
            "hues": [
                hueRange,
                i_colors[0].value,
                i_colors[1].value
            ],
            "spread": spread,
            "randomcolor": randomColor,
            "color": i_colors[2].value,
            "blend": Number(i_blend.value),
            "length": [
                Number(i_minLength.value),
                Number(i_maxLength.value)
            ],
            "spawnodds": Number(i_spawnOdd.value),
            "rgb": [
                rgb,
                Number(i_saturation.value),
                Number(i_speed.value)
            ],
            'store': store
        };

        $.ajax({
            url: '/randomStick/update',
            type: 'POST',
            contentType: 'application/json',
            data: JSON.stringify(json)
        });
    }
}