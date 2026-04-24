let i_color = document.getElementById('color');
let i_lowDensity = document.getElementById('isOn');
let i_rgbOn = document.getElementById('rgbOn');
let i_saturation = document.getElementById('saturation');
let i_speed = document.getElementById('speed');
let time = Date.now();

//span
let s_hue = document.getElementById('hue_value');
let s_saturation = document.getElementById('saturation_value');
let s_speed = document.getElementById('speed_value');

//affect value to inputs and span
if (v_rgb == 1) i_rgbOn.checked = true;
i_color.value = v_color;

i_saturation.value = v_saturation;
s_saturation.innerHTML = v_saturation;

i_speed.value = v_speed;
s_speed.innerHTML = v_speed;

if (v_density == 1) i_lowDensity.checked = true;


//add event listener to all inputs and store button
setEvent();

//send data to flask
function update(store = false) {
	if (Date.now() - time >= 100) {
		time = Date.now();
		let density;
		let rgb;
		let speed;

		if (i_lowDensity.checked) density = 0;
		else density = 1;

		if (i_rgbOn.checked) {
			rgb = 1;
			speed = Number(i_speed.value);
		}
		else {
			rgb = 0;
			speed = 0;
		}

		const json = {
			'color': i_color.value,
			'rgb': [rgb,
				Number(i_saturation.value),
				speed],
			'density': density,
			'store': store
		};

		$.ajax({
			url: '/fillSolid/update',
			type: 'POST',
			contentType: 'application/json',
			data: JSON.stringify(json)
		});
	}
}
