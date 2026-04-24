//inputs
let i_brightness = document.getElementById('brightness');
let i_fps = document.getElementById('fps');
let i_glint = document.getElementById('glinton');
let i_chance = document.getElementById('chance');
let i_time = document.getElementById('time');
let time = Date.now();

//span
let s_watts = document.getElementById('watts');

let s_brightness = document.getElementById('brightness_value');
let s_fps = document.getElementById('fps_value');
let s_chance = document.getElementById('chance_value');
let s_time = document.getElementById('time_value');

//affect value to inputs and span
i_brightness.value = (v_brightness / 2.55) | 0;
s_brightness.innerHTML = (v_brightness / 2.55) | 0;

i_fps.value = v_fps;
s_fps.innerHTML = v_fps;

if (v_glint == 1) i_glint.checked = true;

i_chance.value = v_chance;
s_chance.innerHTML = v_chance;

i_time.value = v_time;
s_time.innerHTML = v_time;

//add event listener to all inputs and store button
setEvent();

//consumption request to server
let refresh = true;

document.onvisibilitychange = function () {
    if (document.visibilityState == 'hidden') refresh = false;
    else refresh = true;
}

setInterval(async () => {
    if (refresh) {
        data = await fetch('/power', {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' }
        });
        data = await data.json();
        s_watts.innerHTML = data.watts | 0;
    }
}, 2000);

//send data
function update(store = false) {
    if (Date.now() - time >= 50) {
        time = Date.now();
        let glint;

        if (i_glint.checked) glint = 1;
        else glint = 0;

        const json = {
            'brightness': Number(i_brightness.value) * 2.55,
            'fps': Number(i_fps.value),
            'glint': {
                'active': glint,
                'chance': Number(i_chance.value),
                'time': Number(i_time.value)
            },
            'store': store
        };

        $.ajax({
            url: '/main/update',
            type: 'POST',
            contentType: 'application/json',
            data: JSON.stringify(json)
        });
    }
}