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
      <div class="box2">
        <h2>Temperature</h2>
        <h3>Max: <input v-model="temporary.maxTemp" type="number" />°C</h3>
        <h3>Min: <input v-model="temporary.minTemp" type="number" /> °C</h3>
      </div>

      <div class="box2">
        <h2>Humidity</h2>
        <h3>Max: <input v-model="temporary.maxHum" type="number" /> %</h3>
        <h3>Min: <input v-model="temporary.minHum" type="number" /> %</h3>
      </div>

      <div class="box2">
        <h2>Sound</h2>
        <h3 style="padding-bottom: 40px">
          Max: <input v-model="temporary.maxNoise" type="number" /> av
          <button @click="info = true">
            <img class="info-btn" src="/img/info.png" />
          </button>
        </h3>
      </div>
    </div>
    <div class="box1">
      <div class="box2">
        <h2>Stale sensor</h2>
        <h3>Limit: <input v-model="temporary.INACTIVE_LIMIT" type="number" /> hours</h3>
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
          <h4 style="font-weight: normal">
            AV is an abbreviation for analog value, which is a way to measure sound waves. To know
            how high you should set this value, inspect your surroundings. The default setting of
            150 av is equivalent to a crowded talking environment. If you live in an urban area or
            close to construction, it is recommended to set it higher. If you live in a more rural,
            quiet area, it is recommended to set it lower. A tip is to try it yourself using
            different values and sound environments.
          </h4>
          <div class="modal-divs">
            <div type="div" @click="info = false">Exit</div>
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
              <button type="button" @click="closeModal">Cancel</button>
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
import { ref, reactive, onMounted, onUnmounted } from 'vue'
import mqtt from 'mqtt'

const settings = useSettingsStore()
const auth = useAuthStore()
const isOpen = ref(false)
const pinInput = ref('')
const errorMessage = ref('')
const info = ref(false)
const emit = defineEmits(['mqtt-publish'])
const API = 'http://localhost:3000'
const client = mqtt.connect('wss://broker.hivemq.com:8884/mqtt')

client.on('connect', () => {
  console.log('MQTT connected')
})

const temporary = reactive({
  maxTemp: 40,
  minTemp: 10,
  maxHum: 60,
  minHum: 10,
  maxNoise: 150,
  INACTIVE_LIMIT: 12,
})
// fetch threshold data from database to update reactive
onMounted(async () => {
  try {
    const settingsResponse = await fetch(`${API}/settings/${auth.householdId}`)
    const settingsData = await settingsResponse.json()

    temporary.maxTemp = settingsData.max_temp
    temporary.minTemp = settingsData.min_temp
    temporary.maxHum = settingsData.max_hum
    temporary.minHum = settingsData.min_hum
    temporary.maxNoise = settingsData.max_noise
    temporary.INACTIVE_LIMIT = settingsData.inactive_limit
  } catch (err) {
    console.error('Failed to fetch settings:', err)
  }
})

onUnmounted(() => {
  client.end()
})

async function confirm() {
  try {
    const response = await fetch(`${API}/verify-pin`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ username: auth.username, pin: pinInput.value }),
    })
    const data = await response.json()
    if (response.ok) {
      try {
        const updateThresholds = await fetch(`${API}/settings/${auth.householdId}/thresholds`, {
          method: 'PUT',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({ thresholds: temporary }),
        })
        const data = await updateThresholds.json()
        const settingsMessage = data.message

        try {
          await fetch(`${API}/${auth.householdId}`, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({
              type: 'thresholds',
              sensor: 'Thresholds',
              message: settingsMessage,
            }),
          })
        } catch (err) {
          console.error('Failed to record event:', err)
        }
      } catch (err) {
        console.error('Failed to record event:', err)
      }

      if (client.connected) {
        client.publish('home/wio/config', JSON.stringify({ thresholds: { ...temporary } }), {
          retain: true,
          qos: 1,
        })
      }

      closeModal()
    } else {
      errorMessage.value = data.error
      pinInput.value = ''
    }
  } catch (err) {
    console.error('Verification error:', err)
    errorMessage.value = 'Something went wrong'
  }
}

function closeModal() {
  isOpen.value = false
  pinInput.value = ''
  errorMessage.value = ''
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
  font-family: 'Roboto', sans-serif;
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
