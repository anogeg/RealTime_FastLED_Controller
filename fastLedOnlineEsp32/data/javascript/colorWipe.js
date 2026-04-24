let i_dir = document.querySelectorAll('input[name="dir"]');

let i_rgbOn = document.getElementById('rgbOn');
let i_saturation = document.getElementById('saturation');
let i_speed = document.getElementById('speed');

let i_bpm = document.getElementById('bpm');
let i_low = document.getElementById('low');
let i_high = document.getElementById('high');

let time = Date.now();

//span
let s_saturation = document.getElementById('saturation_value');
let s_speed = document.getElementById('speed_value');

let s_bpm = document.getElementById('bpm_value');
let s_low = document.getElementById('low_value');
let s_high = document.getElementById('high_value');

//affect value to inputs and span
if (v_rgb == 1) i_rgbOn.checked = true;

i_saturation.value = v_saturation;
s_saturation.innerHTML = v_saturation;

i_speed.value = v_speed;
s_speed.innerHTML = v_speed;

i_bpm.value = v_bpm;
s_bpm.innerHTML = v_bpm;

i_low.value = v_low;
s_low.innerHTML = v_low;

i_high.value = v_high;
s_high.innerHTML = v_high;


//add event listener to all inputs and store button
setEvent();

//send data to server
function update(store = false) {
	if (Date.now() - time >= 100) {
		time = Date.now();
		let rgb;
		let speed;
		let dir;

		for (let i = 0; i < i_dir.length; i++) {
			if (i_dir[i].checked) {
				dir = Number(i_dir[i].value);
				break;
			}
		}

		if (i_rgbOn.checked) {
			rgb = 1;
			speed = Number(i_speed.value);
		}
		else {
			rgb = 0;
		}

		const json = {
			'rgb': [rgb,
				Number(i_saturation.value),
				speed],
			'direction': dir,
			'sin': [Number(i_bpm.value),
			Number(i_low.value),
			Number(i_high.value)],
			'store': store
		};

		$.ajax({
			url: '/colorWipe/update',
			type: 'POST',
			contentType: 'application/json',
			data: JSON.stringify(json)
		});
	}
}
