<template>
  <main class="signup">
    <header class="border">
      <img class="logo" src="/img/HomeSafetyLogo.svg" alt="Home Saftey System" />
    </header>
    <div class="background">
      <div class="container">
        <form class="form-container" @submit.prevent="handleSignUp">
          <div class="form-header">
            <h2>Welcome to the Home Safety System 👋</h2>
            <p>Please enter your details to sign up</p>
          </div>
          <div class="input-group">
            <label for="name" class="input-label">Name</label>
            <input
              id="Name"
              v-model="name"
              type="text"
              class="input-field"
              placeholder="Enter your name"
              required
            />
          </div>
          <div class="input-group">
            <label for="username" class="input-label">Username</label>
            <input
              id="username"
              v-model="username"
              type="text"
              class="input-field"
              placeholder="Enter a unique Username"
              required
            />
          </div>
          <div class="input-group">
            <label for="email" class="input-label">Email</label>
            <input
              id="email"
              v-model="email"
              type="email"
              class="input-field"
              placeholder="Enter your Email"
              required
            />
          </div>

          <div class="input-group">
            <label for="pin" class="input-label">Pin</label>
            <input
              id="pin"
              v-model="pin"
              type="password"
              class="input-field"
              placeholder="Enter Your Pin"
              maxlength="4"
              inputmode="numeric"
              required
            />
          </div>

          <div class="input-group">
            <label for="repeat_pin" class="input-label">Repeat pin</label>
            <input
              id="repeat_pin"
              v-model="repeat_pin"
              type="password"
              class="input-field"
              placeholder="Repeat Your Pin"
              maxlength="4"
              inputmode="numeric"
              required
            />
          </div>

          <div class="input-group" v-if="joinHousehold">
            <label for="householdId" class="input-label"
              >Username of existing household member</label
            >
            <input
              id="householId"
              v-model="householdId"
              type="number"
              min="1"
              step="1"
              class="input-field"
              placeholder="Enter the household-id of the household that you want to join"
            />
          </div>

          <p v-if="errorMessage" class="error-message">{{ errorMessage }}</p>

          <div class="input-group checkbox">
            <div class="household">
              <input type="checkbox" id="household" v-model="joinHousehold" class="checkbox" />
              <label for="household">Join existing household</label>
            </div>
          </div>

          <button type="submit" class="form-btn">Sign Up</button>
        </form>
      </div>
    </div>
  </main>
</template>

<script setup>
import { ref } from 'vue'
import { useRouter } from 'vue-router'

const router = useRouter()

const username = ref('')
const name = ref('')
const pin = ref('')
const email = ref('')
const repeat_pin = ref('')

const errorMessage = ref('')

const joinHousehold = ref(false)
const householdId = ref('')

const API = 'http://localhost:3000'

async function handleSignUp() {
  if (joinHousehold.value && householdId.value === '') {
    errorMessage.value = 'Please enter a household-id to join their household'
    return
  }
  if (
    pin.value === repeat_pin.value &&
    pin.value.length === 4 &&
    /^[^\s@]+@[^\s@]{4,}\.[^\s@]{2,3}$/.test(email.value)
  ) {
    const newUser = {
      username: username.value,
      name: name.value,
      email: email.value,
      pin: pin.value,
    }
    if (householdId.value) {
      newUser.household_id = householdId.value
    }

    try {
      const response = await fetch(`${API}/signup`, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(newUser),
      })
      const data = await response.json()

      if (response.ok) {
        // Account successfully created
        console.log(data.message)
        router.replace('/')
      } else {
        // Error from the backend, username or email already exists or the household id is incorrect
        errorMessage.value = data.error
      }
    } catch (err) {
      // network or server error
      console.error('Sign up error:', err)
    }
  } else if (pin.value != repeat_pin.value) {
    errorMessage.value = "Pins doesn't match"
    pin.value = ''
    repeat_pin.value = ''
  } else if (!/^[^\s@]+@[^\s@]{4,}\.[^\s@]{2,3}$/.test(email.value)) {
    errorMessage.value = 'Invalid email address'
    email.value = ''
  } else if (pin.value.length != 4) {
    errorMessage.value = 'Pin must be a 4 digits long'
    pin.value = ''
    repeat_pin.value = ''
  }
}
</script>

<style scoped>
@import url('https://fonts.googleapis.com/css2?family=Roboto:ital,wght@0,100..900;1,100..900&display=swap');
.signup {
  font-family: 'Roboto', sans-serif;
}
.background {
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  min-height: 100vh;
  background-color: #f5fbff;
}

.border {
  width: 100%;
  background: #054650;
  box-shadow: 0 4px 4px rgba(0, 0, 1, 0.18);
  display: flex;
  align-items: center;
  justify-content: center;
  padding: 8px 16px;
  position: fixed;
  top: 0;
  left: 0;
  height: 40px;
  z-index: 1000;
}

.logo {
  position: absolute;
  left: 50%;
  transform: translateX(-50%);
  width: 250px;
  height: auto;
}

.container {
  display: flex;
  align-items: center;
  justify-content: center;
  padding: 20px;
}

.form-container {
  position: relative;
  background-color: #eeeeee;
  padding: 50px 40px;
  width: 100%;
  max-width: 450px;
  border-radius: 8px;
  border: 20px;
  overflow: hidden;
  box-shadow: 0px 5px 15px 1px rgba(0, 0, 0, 0.5);
  display: flex;
  flex-direction: column;
  gap: 20px;
  margin-top: 50px;
}

.form-header {
  position: relative;
}
.form-header h2 {
  font-weight: 600;
}

.form-header p {
  font-weight: 350;
}
.input-group {
  position: relative;
  display: flex;
  flex-direction: column;
}

.input-field {
  height: 48px;
  padding-inline: 14px;
  border: none;
  border-radius: 15px;
  width: 100%;
  outline: none;
  cursor: text;
  align-self: center;
}

.input-label {
  font-size: small;
  font-weight: 400;
  margin-bottom: 1px;
}

.checkbox {
  display: flex;
  justify-content: space-between;
  gap: 10px;
  font-size: 14px;
  font-weight: 400;
}

.household {
  display: flex;
  align-items: center;
  gap: 5px;
}

.form-btn {
  background-color: #054650;
  color: white;
  font-weight: bold;
  font-size: 15px;
  display: flex;
  justify-content: center;
  align-items: center;
  gap: 10px;
  border: none;
  padding: 10px 150px;
  border-radius: 15px;
  align-self: center;
  cursor: pointer;
}

.form-btn:hover {
  text-decoration: underline;
  opacity: 0.8;
}

.error-message {
  color: #ff7f50;
  font-size: 14px;
  text-align: center;
  margin-top: 5px;
}
</style>
