//inputs
let i_palette = document.querySelectorAll('input[name="preset"]');
let i_colors = document.querySelectorAll('#color');
let i_dir = document.querySelectorAll('input[name="dir"]');
let i_blendType = document.getElementById('no');
let i_deltaIndex = document.getElementById('deltaIndex');
let i_bpm = document.getElementById('bpm');
let i_low = document.getElementById('low');
let i_high = document.getElementById('high');
let time = Date.now();

//span
let s_deltaIndex = document.getElementById('deltaIndex_value');
let s_bpm = document.getElementById('bpm_value');
let s_low = document.getElementById('low_value');
let s_high = document.getElementById('high_value');

//affect value to inputs and span
i_deltaIndex.value = v_deltaIndex;
s_deltaIndex.innerHTML = v_deltaIndex;

for (let i = 0; i < i_dir.length; i++) {
	if (i_dir[i].value == v_direction) {
		i_dir[i].checked = true;
		break;
	}
}

i_bpm.value = v_bpm;
s_bpm.innerHTML = v_bpm;
i_low.value = v_low;
s_low.innerHTML = v_low;
i_high.value = v_high;
s_high.innerHTML = v_high;

if (v_blendType == 0) i_blendType.checked = true;

for (let i = 0; i < i_palette.length; i++) {
	if (i_palette[i].value == v_palette) {
		i_palette[i].checked = true;
		break;
	}
}

for (let i = 0; i < i_colors.length; i++) {
	i_colors[i].value = v_colors[i];
}


//add event listener to all inputs and store button
setEvent();

//send data to flask
function update(store) {
	if (Date.now() - time >= 100) {
		time = Date.now();
		let dir;
		let blendtype;
		let palette;

		for (let i = 0; i < i_dir.length; i++) {
			if (i_dir[i].checked) {
				dir = Number(i_dir[i].value);
				break;
			}
		}

		if (i_blendType.checked) blendtype = 0;
		else blendtype = 1;

		for (let i = 0; i < i_palette.length; i++) {
			if (i_palette[i].checked) {
				palette = Number(i_palette[i].value);
				break;
			}
		}

		const json = {
			'deltaindex': Number(i_deltaIndex.value),
			'direction': dir,
			'sin': [Number(i_bpm.value),
			Number(i_low.value),
			Number(i_high.value)],
			'palette': {
				"palette": palette,
				"color1": i_colors[0].value,
				"color3": i_colors[1].value,
				"color2": i_colors[2].value,
				"color4": i_colors[3].value,
				"blendtype": blendtype
			},
			'store': store
		};

		$.ajax({
			url: '/fillPalette/update',
			type: 'POST',
			contentType: 'application/json',
			data: JSON.stringify(json)
		});
	}
}
