<template>
  <main class="login">
    <header class="border">
      <img class="logo" src="/img/HomeSafetyLogo.svg" alt="Home Saftey System" />
    </header>
    <div class="background">
      <div class="container">
        <form class="form-container" @submit.prevent="handleLogin">
          <div class="form-header">
            <h2>Welcome back to the Home Safety System 👋</h2>
            <p>Please enter your details to sign in</p>
          </div>
          <div class="input-group">
            <input
              id="username"
              v-model="username"
              type="text"
              class="input-field"
              placeholder="Enter Username"
              required
            />
          </div>
          <div class="input-group">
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

          <p v-if="errorMessage" class="error-message">{{ errorMessage }}</p>

          <div class="input- group checkbox">
            <div class="remember">
              <input type="checkbox" id="remember-me" class="checkbox-field" />
              <label for="remember-me">Remember me</label>
            </div>
            <div class="form-col">
              <p>Don't have an account? <router-link to="/signup">Sign up</router-link></p>
            </div>
          </div>
          <button type="submit" class="form-btn">Sign In</button>
        </form>
      </div>
    </div>
  </main>
</template>

<script setup>
import { ref } from 'vue'
import { useRouter } from 'vue-router'
import { useAuthStore } from '@/stores/auth'

const router = useRouter()
const auth = useAuthStore()

const username = ref('')
const pin = ref('')
const errorMessage = ref('')

const API = 'http://localhost:3000'

async function handleLogin() {
  try {
    const response = await fetch(`${API}/login`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ username: username.value, pin: pin.value }),
    })
    const data = await response.json()
    if (response.ok) {
      auth.username = data.username
      auth.name = data.name
      auth.email = data.email
      auth.householdMembers = data.householdMembers
      auth.householdId = data.householdId
      router.replace('/home')
    } else {
      if (response.status === 404) {
        errorMessage.value = data.error
        username.value = ''
        pin.value = ''
      } else if (response.status === 400) {
        errorMessage.value = data.error
        pin.value = ''
      }
    }
  } catch (err) {
    console.error('Log in error:', err)
    errorMessage.value = 'Something went wrong'
  }
}
</script>

<style scoped>
@import url('https://fonts.googleapis.com/css2?family=Roboto:ital,wght@0,100..900;1,100..900&display=swap');
.login {
  font-family: 'Roboto', sans-serif;
  font-weight: 600;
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
}

.input-field {
  height: 48px;
  padding-inline: 14px;
  border: none;
  border-radius: 15px;
  width: 100%;
  outline: none;
  cursor: text;
}

.checkbox {
  display: flex;
  justify-content: space-between;
  gap: 10px;
  font-size: 14px;
  font-weight: 400;
}

.remember {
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
