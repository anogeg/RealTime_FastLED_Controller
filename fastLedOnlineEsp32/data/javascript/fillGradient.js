//inputs
let reverse_button = document.querySelector('.reverse');

let i_color1 = document.getElementById('color1');
let i_color2 = document.getElementById('color2');
let i_lenghthue = document.getElementById('short');
let time = Date.now();

//affect value to inputs and span
i_color1.value = v_color1;
i_color2.value = v_color2;
if (v_lenghthue) i_lenghthue.checked = true;


//add event listener to all inputs and store button
setEvent();

reverse_button.addEventListener('click', () => {
    const color = i_color1.value;
    i_color1.value = i_color2.value;
    i_color2.value = color;
    update();
});

//send data to flask
function update(store) {
    if (Date.now() - time >= 100) {
        time = Date.now();
        let lenghthue;
        
        if(i_lenghthue.checked) lenghthue = 1;
        else lenghthue = 0;

        const json = {
            'color1': i_color1.value,
            'color2': i_color2.value,
            'lenghthue': lenghthue,
            'store': store
        };

        $.ajax({
            url: '/fillGradient/update',
            type: 'POST',
            contentType: 'application/json',
            data: JSON.stringify(json)
        });
    }
}
