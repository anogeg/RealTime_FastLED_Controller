//inputs
let i_color1 = document.getElementById('color1');
let i_color2 = document.getElementById('color2');
let i_totalSteps = document.getElementById('totalsteps');
let time = Date.now();

//affect value to inputs and span
i_color1.value = v_colors[0];
i_color2.value = v_colors[1];
i_totalSteps.value = v_totalSteps


//add event listener to all inputs and store button
setEvent();


//send data to flask
function update(store) {
    if (Date.now() - time >= 100) {
        time = Date.now();

        const json = {
            'color1': i_color1.value,
            'color2': i_color2.value,
            'totalsteps': Number(i_totalSteps.value),
            'store': store
        };

        $.ajax({
            url: '/fade/update',
            type: 'POST',
            contentType: 'application/json',
            data: JSON.stringify(json)
        });
    }
}

function fadeBorder() {
    document.getElementById("html").style.background = "linear-gradient(135deg, " + i_color1.value + ", " + i_color2.value + ")";
}