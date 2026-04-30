<template>
  <header class="border">
    <img class="border-logo" src="/img/HomeSafetyLogo.png" alt="Home Saftey System" />
    <span class="border-text">Home Saftey System</span>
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

        <div class="input-group checkbox">
          <div class="form-col remember">
            <input type="checkbox" id="remember-me" class="checkbox-field" />
            <label for="remember-me">Remember me</label>
          </div>
          <div class="form-col">
            <a href="#" class="form-link">Forgot password?</a>
          </div>
        </div>
        <button type="submit" class="form-btn">Sign In</button>
      </form>
    </div>
  </div>
</template>

<script setup>
import { ref } from 'vue'
import { useRouter } from 'vue-router'
import { useAuthStore } from '@/stores/auth'

const router = useRouter()
const auth = useAuthStore()

const defaultUsername = ref('admin')
const defaultPin = ref('1234')

const username = ref('')
const pin = ref('')
const errorMessage = ref('')

function handleLogin() {
  if (defaultUsername.value === username.value && defaultPin.value === pin.value) {
    auth.username = username.value
    auth.pin = pin.value
    router.replace('/home')
  } else {
    errorMessage.value = 'Invalid username or pin'
    username.value = ''
    pin.value = ''
  }
}
</script>

<style scoped>
.background {
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  min-height: 100vh;
  background-color: #f5fbff;
}

.border {
  background-color: #054650;
  align-self: stretch;
  padding: 5px;
  display: flex;
  align-items: center;
  justify-content: center;
  gap: 12px;
}

.border-logo {
  width: 40px;
  height: 40px;
}

.border-text {
  background-image: linear-gradient(to right, #3592ff, #4cadfd, #07ebfd);
  color: transparent;
  background-clip: text;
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
