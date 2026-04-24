function setEvent() {
    let inputs = document.querySelectorAll('input');

    for (let i = 0; i < inputs.length; i++) {
        inputs[i].addEventListener('change', () => {
            update();
        });
        inputs[i].addEventListener('input', () => {
            update();
        });
    }

    let store_button = document.getElementsByClassName('store')[0];
    store_button.addEventListener('click', (event) => {
        update(true);
        event.target.innerHTML = "OK !";
		event.target.style.backgroundColor = "#5f5";
        event.target.style.boxShadow = "none";
        event.target.style.border = "none";
    });
}

function updateDisplayedValue(value, id) {
	document.getElementById(id).innerHTML = value;
}

function verifyOrdinality(minId, maxId){
    let minInput = document.getElementById(minId);
    let maxInput = document.getElementById(maxId);


    if (Number(minInput.value) > Number(maxInput.value) - 1 && document.activeElement == minInput){
        maxInput.value = Number(minInput.value) + 1;
        updateDisplayedValue(Number(maxInput.value), maxId + "_value");
    }
    else if (Number(maxInput.value) < Number(minInput.value) + 1 && document.activeElement == maxInput){
        minInput.value = Number(maxInput.value) - 1;
        updateDisplayedValue(minInput.value, minId + "_value");
    }
}