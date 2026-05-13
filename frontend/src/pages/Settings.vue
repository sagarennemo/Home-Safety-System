<template>
  <main class="home">
    <nav class="topnav">
      <router-link to="/home">
        <img class="settings" src="/img/home.svg" />
      </router-link>
      <img class="logo" src="/img/HomeSafetyLogo.svg" />
    </nav>

    <div class="setting-box">
      <h1>Settings</h1>
    </div>

    <div class="box1">
      <div class="box2" >
        <h2>Temperature</h2>
        <h3> Max:
            <input v-model="temporary.maxTemp" type="number" />°C
        </h3>
        <h3 >Min: 
            <input v-model="temporary.minTemp" type="number" /> °C
        </h3>
      </div>

      <div class="box2" >
        <h2>Humidity</h2>
        <h3>Max:
            <input v-model="temporary.maxHum" type="number" /> %
        </h3>
        <h3>Min:
            <input v-model="temporary.minHum" type="number" /> %
        </h3>
      </div>

      <div class="box2" >
        <h2>Sound</h2>
        <h3 style="padding-bottom:40px">Max: 
            <input v-model="temporary.maxNoise" type="number" /> av 
            <button @click="info = true">
                <img class="info-btn" src="/img/info.png" />
            </button>
        </h3>
      </div>
    </div>
    <div class="box1">
      <div class="box2">
        <h2>Stale sensor</h2>
        <h3>Limit:
          <input v-model="temporary.INACTIVE_LIMIT" type="number" /> hours
        </h3>
      </div>
    </div>
    <button class="confirm-btn" @click="isOpen = true">
        <h3>Confirm</h3>
    </button>
    <!--info popup-->
    <teleport to="body">
        <div class="modal-bg" v-if="info">
            <div class="modal">
                <h3>AV info</h3>
                <h4 style="font-weight:normal">AV is an abbreviation for analog value, which is a way to measure sound waves. 
                    To know how high you should set this value, inspect your surroundings.
                    The default setting of 150 av is equivalent to a crowded talking environment.
                    If you live in an urban area or close to construction, it is recommended to set it higher.
                    If you live in a more rural, quiet area, it is recommended to set it lower.
                    A tip is to try it yourself using different values and sound environments.
                </h4>
                <div class="modal-divs">
                    <div type="div" @click="(info = false)">Exit</div>
                </div>
            </div>
        </div>
    </teleport>

    <!--password popup-->
    <teleport to="body">
      <div class="modal-bg" v-if="isOpen">
        <div class="modal">
          <p>Enter PIN</p>
          <form @submit.prevent="confirm">
            <input
              id="pin"
              v-model="pinInput"
              type="password"
              class="input-field"
              placeholder="Enter Your Pin"
              maxlength="4"
              inputmode="numeric"
              required
            />

            <p v-if="errorMessage" class="error-message">{{ errorMessage }}</p>
            <div class="modal-buttons">
              <button type="submit">Confirm</button>
              <button type="button" @click="((isOpen = false), (errorMessage = ''))">Cancel</button>
            </div>
          </form>
        </div>
      </div>
    </teleport>
  </main>
</template>

<script setup>
import { useSettingsStore } from '@/stores/settings'
import { useAuthStore } from '@/stores/auth'
import { ref, reactive } from 'vue'
import mqtt from 'mqtt'

const settings = useSettingsStore()
const auth = useAuthStore()
const isOpen = ref(false)
const pinInput = ref('')
const errorMessage = ref('')
const info = ref(false)

const client = mqtt.connect('wss://broker.hivemq.com:8884/mqtt')

client.on('connect', () => {
  console.log('MQTT connected')
})

const temporary = reactive({
  maxTemp: settings.maxTemp,
  minTemp: settings.minTemp,
  maxHum: settings.maxHum,
  minHum: settings.minHum,
  maxNoise: settings.maxNoise,
  INACTIVE_LIMIT: settings.INACTIVE_LIMIT

})

function confirm() {
  if (pinInput.value === auth.pin) {

    settings.maxTemp = temporary.maxTemp
    settings.minTemp = temporary.minTemp
    settings.maxHum = temporary.maxHum
    settings.minHum = temporary.minHum
    settings.maxNoise = temporary.maxNoise
    settings.INACTIVE_LIMIT = temporary.INACTIVE_LIMIT

    const payload = {
      thresholds: {
        maxTemp: temporary.maxTemp,
        minTemp: temporary.minTemp,
        maxHum: temporary.maxHum,
        minHum: temporary.minHum,
        maxNoise: temporary.maxNoise
      }
    }

    client.publish(
      'home/wio/config',
      JSON.stringify(payload)
    )

    isOpen.value = false
    pinInput.value = ''
    errorMessage.value = ''

  } else {
    errorMessage.value = 'Incorrect pin'
    pinInput.value = ''
  }
}
</script>

<style>

.home {
  color: #484654;
  width: 100%;
  min-height: 100vh;
  background: #ffffff;
  padding-bottom: 40px;
  padding-top: 70px;
  display: flex;
  flex-direction: column;
  align-items: center;
}

.topnav {
  width: 100%;
  background: #054650;
  box-shadow: 0 4px 4px rgba(0, 0, 1, 0.18);

  display: flex;
  align-items: center;
  justify-content: space-between;

  padding: 8px 16px;
  position: fixed;
  top: 0;
  left: 0;
  height: 40px;
  z-index: 1000;
}

.settings {
  height: 37px;
  width: 37px;
}

.logo {
  position: absolute;
  left: 50%;
  transform: translateX(-50%);
  width: 250px;
  height: auto;
}

.setting-box {
  width: 100%;
  max-width: 980px;
  background: #ffffff;
  margin-top: 5px;
}

.box1 {
  width: 100%;
  max-width: 1000px;
  display: flex;
  gap: 20px;
  margin-top: 20px;
}

.box2 {
  flex: 1;
  box-shadow: 0 4px 4px rgba(0, 0, 1, 0.18);
  padding: 15px;
  border-radius: 10px;
  align-content: center;
  background: #eeeeee;
  justify-content: center;
}

.info-btn {
    height: 15px;
    width: 15px;
}

.confirm-btn {
  background: #484654;
  color: white;
  font-weight: bold;
  padding: 1px 35px;
  border: white solid;
  border-radius: 10px;
  cursor: pointer;
  margin-top: 25px;
}

.modal-bg {
  position: fixed;
  top: 0;
  left: 0;
  width: 100vw;
  height: 100vh;
  background-color: rgba(0, 0, 0, 0.5);
  display: flex;
  justify-content: center;
  align-items: center;
}

.modal {
  position: relative;
  background-color: #eeeeee;
  padding: 50px 100px;
  border-radius: 8px;
  box-shadow: 0px 5px 15px 1px rgba(0, 0, 0, 0.5);
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 10px;
}

.modal input {
  height: 48px;
  padding-inline: 14px;
  border: none;
  border-radius: 15px;
  width: 100%;
  outline: none;
  cursor: text;
}

.modal-buttons {
  display: flex;
  justify-content: center;
  gap: 15px;
}
.modal button[type='submit'] {
  background: #054650;
  color: white;
  padding: 10px 30px;
  border: none;
  border-radius: 8px;
  cursor: pointer;
  margin-top: 10px;
}

.modal button[type='button'] {
  background: #ccc;
  color: #333;
  padding: 10px 30px;
  border: none;
  border-radius: 8px;
  cursor: pointer;
  margin-top: 10px;
}

.error-message {
  color: #ff7f50;
  font-size: 14px;
  text-align: center;
}

</style>